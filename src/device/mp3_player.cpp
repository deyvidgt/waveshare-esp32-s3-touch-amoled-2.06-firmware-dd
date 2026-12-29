// MP3 do cartao SD. Ver mp3_player.h.
#include "mp3_player.h"
#include <Arduino.h>
#include <SD.h>
#include <SD_MMC.h>
#ifndef SD
#define SD SD_MMC
#endif
#include <AudioFileSourceSD.h>
#include <AudioGeneratorMP3.h>
#include <AudioOutput.h>
#include <stdio.h>
#include <string.h>
#include "pins.h"
#include "../config/PinConfig.h"


namespace {

// Saida do decodificador: converte a taxa do arquivo para 16 kHz e envia ao I2S.
// Reamostragem por vizinho mais proximo (sem filtro): qualidade limitada, mas simples.
class I2sOut : public AudioOutput {
 public:
  bool begin() override { n = 0; srcRate = 44100; acc = 0; return true; }
  bool ConsumeSample(int16_t sample[2]) override {
    acc += 16000;
    while (acc >= srcRate) {
      acc -= srcRate;
      buf[2 * n] = sample[0];
      buf[2 * n + 1] = sample[1];
      if (++n == FRAMES) flush();
    }
    return true;
  }
  bool SetRate(int hz) override { srcRate = hz > 0 ? hz : 44100; return true; }
  bool SetChannels(int) override { return true; }
  bool stop() override { flush(); return true; }

 private:
  static const int FRAMES = 256;
  int16_t buf[FRAMES * 2];
  int n = 0, srcRate = 44100, acc = 0;
  void flush() {
    if (n) audioWriteStereo(buf, n);
    n = 0;
  }
};

AudioFileSourceSD* src = nullptr;
AudioGeneratorMP3* dec = nullptr;
I2sOut* outp = nullptr;
bool mounted = false, paused = false;

bool isMp3(const String& name) {
  String low = name;
  low.toLowerCase();
  return low.endsWith(".mp3");
}

}  // namespace

bool mp3Begin() {
  if (mounted) return true;
  // SDMMC 1-bit: CMD=1, CLK=2, D0=3
  mounted = SD_MMC.begin("/sdcard", true);
  Serial.printf("[SDMMC 1-bit] %s\n", mounted ? "montado" : "nao encontrado");
  return mounted;
}

int mp3List(char* out, size_t n) {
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
    if (!isMp3(name)) continue;
    size_t len = name.length() + 1;          // nome + \n
    if (used + len + 1 > n) break;           // sem espaco: lista truncada
    memcpy(out + used, name.c_str(), name.length());
    used += name.length();
    out[used++] = '\n';
    out[used] = 0;
    count++;
  }
  root.close();
  return count;
}

void mp3Stop() {
  if (dec) {
    if (dec->isRunning()) dec->stop();
    delete dec;
    dec = nullptr;
  }
  if (outp) { outp->stop(); delete outp; outp = nullptr; }
  if (src) { delete src; src = nullptr; }
  paused = false;
  digitalWrite(PIN_AMP, LOW);
}

bool mp3Play(const char* path) {
  if (!mp3Begin()) return false;
  mp3Stop();
  char full[96];
  snprintf(full, sizeof(full), "%s%s", path[0] == '/' ? "" : "/", path);
  src = new AudioFileSourceSD(full);
  if (!src->isOpen()) { mp3Stop(); return false; }
  outp = new I2sOut();
  dec = new AudioGeneratorMP3();
  if (!dec->begin(src, outp)) { mp3Stop(); return false; }
  paused = false;
  digitalWrite(PIN_AMP, HIGH);
  return true;
}

void mp3Pause(bool on) {
  if (!dec) return;
  paused = on;
  digitalWrite(PIN_AMP, on ? LOW : HIGH);
}

bool mp3Active() { return dec != nullptr; }
bool mp3Paused() { return paused; }

void mp3Loop() {
  if (!dec || paused) return;
  // Varias frames por volta do loop para acompanhar o tempo real
  for (int i = 0; i < 8; i++) {
    if (!dec->isRunning()) { mp3Stop(); return; }   // fim da faixa
    if (!dec->loop()) { mp3Stop(); return; }
  }
}
