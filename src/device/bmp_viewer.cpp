// BMP do cartao SD para a Galeria. Decodifica por linha (pouca RAM) e reduz
// por vizinho mais proximo. Suporta 24 e 32 bits sem compressao.
#include "bmp_viewer.h"
#include <Arduino.h>
#include <SD_MMC.h>
#define SD SD_MMC
#include <string.h>
#include "mp3_player.h"   // mp3Begin(): monta o cartao SD

namespace {
const int MAX_SRC_W = 800;

uint32_t le32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
uint16_t le16(const uint8_t* p) { return p[0] | (p[1] << 8); }

bool isBmp(const String& name) {
  String low = name;
  low.toLowerCase();
  return low.endsWith(".bmp");
}
}  // namespace

int bmpList(char* out, size_t n) {
  if (!mp3Begin()) return -1;
  out[0] = 0;
  File root = SD.open("/");
  if (!root || !root.isDirectory()) return -1;
  size_t used = 0;
  int count = 0;
  for (File f = root.openNextFile(); f; f = root.openNextFile()) {
    if (f.isDirectory()) { f.close(); continue; }
    String name = f.name();
    f.close();
    if (name.startsWith("/")) name = name.substring(1);
    if (!isBmp(name)) continue;
    if (used + name.length() + 2 > n) break;
    memcpy(out + used, name.c_str(), name.length());
    used += name.length();
    out[used++] = '\n';
    out[used] = 0;
    count++;
  }
  root.close();
  return count;
}

bool bmpDraw(const char* path, uint16_t* fb, int fw, int fh) {
  if (!mp3Begin()) return false;
  File f = SD.open(path);
  if (!f) return false;

  uint8_t hdr[54];
  if (f.read(hdr, 54) != 54 || hdr[0] != 'B' || hdr[1] != 'M') { f.close(); return false; }
  uint32_t dataOff = le32(hdr + 10);
  int32_t w = (int32_t)le32(hdr + 18);
  int32_t hRaw = (int32_t)le32(hdr + 22);
  uint16_t bpp = le16(hdr + 28);
  uint32_t comp = le32(hdr + 30);
  bool bottomUp = hRaw > 0;
  int32_t h = bottomUp ? hRaw : -hRaw;
  bool ok24 = bpp == 24 && (comp == 0);
  bool ok32 = bpp == 32 && (comp == 0 || comp == 3);
  if (!(ok24 || ok32) || w <= 0 || h <= 0 || w > MAX_SRC_W) {
    Serial.printf("[BMP] formato nao suportado: %s (%ldx%ld, %u bpp, comp %lu)\n", path, (long)w, (long)h, bpp, (unsigned long)comp);
    f.close();
    return false;
  }
  int bytesPP = bpp / 8;
  uint32_t rowBytes = ((w * bpp + 31) / 32) * 4;   // linhas alinhadas em 4 bytes
  static uint8_t row[MAX_SRC_W * 4];

  // Escala para caber, mantendo proporcao, centralizado (faixas pretas nas sobras)
  int dw, dh;
  if ((int32_t)w * fh <= h * fw) { dh = fh; dw = (int)((int32_t)w * fh / h); }
  else                           { dw = fw; dh = (int)(h * fw / w); }
  if (dw < 1) dw = 1;
  if (dh < 1) dh = 1;
  int ox = (fw - dw) / 2, oy = (fh - dh) / 2;
  for (int i = 0; i < fw * fh; i++) fb[i] = 0;

  int cached = -1;
  for (int dy = 0; dy < dh; dy++) {
    int sy = (int)((int32_t)dy * h / dh);
    if (sy != cached) {
      uint32_t fileRow = bottomUp ? (uint32_t)(h - 1 - sy) : (uint32_t)sy;
      f.seek(dataOff + fileRow * rowBytes);
      if (f.read(row, rowBytes) != (int)rowBytes) { f.close(); return false; }
      cached = sy;
    }
    uint16_t* line = fb + (oy + dy) * fw + ox;
    for (int dx = 0; dx < dw; dx++) {
      int sx = (int)((int32_t)dx * w / dw);
      const uint8_t* p = row + sx * bytesPP;   // ordem BGR(A)
      uint8_t b = p[0], g = p[1], r = p[2];
      line[dx] = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
    }
  }
  f.close();
  return true;
}
