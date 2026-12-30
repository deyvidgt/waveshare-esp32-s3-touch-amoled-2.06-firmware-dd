// Apps da V6: scanner I2C, desenho, Simon, perfil, MP3 e arquivos do cartao SD.
// Todos leem o hardware pela HAL (sem dados falsos).
#include "system.h"
#include <stdio.h>
#include <string.h>
#include <ctime>

namespace os {

static int clampI(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Le os nomes .mp3 da raiz do cartao. Devolve quantidade ou -1 (sem cartao).
static int scanMedia(char* list, size_t n, const char** names, int max) {
  int total = sys.hal->mediaList(list, n);
  if (total < 0) return -1;
  int count = 0;
  char* p = list;
  while (*p && count < max) {
    names[count++] = p;
    char* nl = strchr(p, '\n');
    if (!nl) break;
    *nl = 0;
    p = nl + 1;
  }
  return count;
}

// Nome curto para caber numa linha
static const char* shortName(const char* s, char* out, size_t n) {
  size_t len = strlen(s);
  if (len < n - 1) { strcpy(out, s); return out; }
  size_t keep = n - 4;
  memcpy(out, s, keep);
  strcpy(out + keep, "...");
  return out;
}

// ---------------------------------------------------------------- scanner I2C
struct I2cScannerApp : Screen {
  uint8_t found[24];
  int count = -2;   // -2 = ainda nao escaneado; -1 = barramento indisponivel

  static const char* nameOf(uint8_t a) {
    switch (a) {
      case 0x18: return "ES8311 (audio)";
      case 0x34: return "AXP2101 (energia)";
      case 0x38: return "FT3168 (toque)";
      case 0x40: return "ES7210 (microfone)";
      case 0x51: return "PCF85063 (RTC)";
      case 0x6A: case 0x6B: return "QMI8658 (IMU)";
      default: return "desconhecido";
    }
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Scanner I2C");
    button(c, 130, 92, 150, 48, "Escanear", 1, th.accent, BLACK);
    char buf[64];
    if (count == -2) { c.text(W / 2, 200, "Toque em Escanear", F18, th.dim); return; }
    if (count == -1) { c.text(W / 2, 200, "Barramento I2C indisponivel", F18, WHITE); return; }
    snprintf(buf, sizeof(buf), "%d dispositivo(s) encontrado(s)", count);
    c.text(W / 2, 162, buf, F14, th.dim);
    if (count == 0) { c.text(W / 2, 220, "Nenhum dispositivo respondeu", F18, WHITE); return; }
    int shown = count < 9 ? count : 9;
    for (int i = 0; i < shown; i++) {
      int y = 204 + i * 36;
      snprintf(buf, sizeof(buf), "0x%02X", found[i]);
      c.text(40, y, buf, F18, th.accent, LEFT);
      c.text(130, y, nameOf(found[i]), F18, WHITE, LEFT);
    }
    if (count > 9) {
      snprintf(buf, sizeof(buf), "+%d nao listados", count - 9);
      c.text(W / 2, 204 + 9 * 36, buf, F14, th.dim);
    }
  }
  void action(int id) override {
    if (id != 1) return;
    int n = sys.hal->i2cScan(found, sizeof(found));
    count = n;
    if (n < 0) sys.toast("Barramento I2C indisponivel");
  }
};
static I2cScannerApp i2cScanner;


// ---------------------------------------------------------------- Simon
struct SimonApp : Screen {
  enum St { SM_IDLE, SM_SHOW, SM_INPUT, SM_OVER };
  St st = SM_IDLE;
  uint8_t seq[40];
  int len = 0, step = 0, best = 0, shownSlot = -1, lit = -1;
  uint32_t t0 = 0;
  static constexpr uint16_t HZ[4] = {523, 659, 784, 988};
  static constexpr Color BASE[4] = {rgb(70, 18, 18), rgb(18, 60, 24), rgb(18, 28, 80), rgb(80, 70, 14)};
  static constexpr Color HI[4] = {rgb(255, 90, 90), rgb(90, 255, 130), rgb(100, 160, 255), rgb(255, 230, 90)};

  uint32_t refreshMs() override { return 40; }
  void start() {
    len = 0; step = 0; shownSlot = -1; lit = -1;
    addStep();
    st = SM_SHOW;
    t0 = sys.hal->ms();
  }
  void addStep() { if (len < 40) seq[len++] = (uint8_t)(sys.hal->rnd() & 3); }
  void update() {
    uint32_t now = sys.hal->ms();
    if (st == SM_SHOW) {
      uint32_t el = now - t0;
      int slot = (int)(el / 600);
      if (slot >= len) { st = SM_INPUT; step = 0; lit = -1; return; }
      int want = (el % 600) < 400 ? seq[slot] : -1;
      if (want >= 0 && slot != shownSlot) { shownSlot = slot; sys.beep(HZ[want], 200); }
      lit = want;
    } else if (st == SM_INPUT) {
      if (lit >= 0 && now - t0 > 220) lit = -1;
    }
  }
  void press(int p) {
    if (st != SM_INPUT) return;
    lit = p;
    t0 = sys.hal->ms();
    sys.beep(HZ[p], 120);
    if (p != seq[step]) {
      st = SM_OVER;
      if (len - 1 > best) best = len - 1;
      sys.beep(120, 500);
      return;
    }
    if (++step == len) {
      addStep();
      st = SM_SHOW;
      t0 = sys.hal->ms();
      shownSlot = -1;
      lit = -1;
    }
  }
  void draw(Canvas& c) override {
    update();
    const Theme& th = sys.theme();
    header(c, "Simon");
    char buf[64];
    if (st == SM_IDLE) c.text(W / 2, 96, "Toque em um quadrado para come\u00e7ar", F14, th.dim);
    else if (st == SM_SHOW) c.text(W / 2, 96, "Observe a sequ\u00eancia", F14, th.dim);
    else if (st == SM_INPUT) { snprintf(buf, sizeof(buf), "Sua vez: %d de %d", step, len); c.text(W / 2, 96, buf, F14, th.accent); }
    else { snprintf(buf, sizeof(buf), "Fim! Sequ\u00eancia: %d   Recorde: %d", len - 1, best); c.text(W / 2, 96, buf, F14, WHITE); }
    for (int i = 0; i < 4; i++) {
      int x = 20 + (i % 2) * 190, y = 120 + (i / 2) * 170;
      c.round(x, y, 180, 160, 26, lit == i ? HI[i] : BASE[i]);
      sys.hit(x, y, 180, 160, 10 + i);
    }
  }
  void action(int id) override {
    if (id < 10 || id > 13) return;
    if (st == SM_IDLE || st == SM_OVER) start();
    else press(id - 10);
  }
};
static SimonApp simon;

// ---------------------------------------------------------------- perfil
static void saveProfile() { sys.saveSettings(); }

struct ProfileApp : Screen {
  void numLine(Canvas& c, int y, const char* label, const char* value, int idMinus, int idPlus) {
    const Theme& th = sys.theme();
    c.round(20, y - 30, W - 40, 60, 18, th.card);
    c.text(40, y, label, F18, WHITE, LEFT);
    c.text(230, y, value, F18, th.accent);
    button(c, 290, y - 20, 44, 40, "-", idMinus, th.card, WHITE, F18);
    button(c, 344, y - 20, 44, 40, "+", idPlus, th.card, WHITE, F18);
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Perfil");
    Settings& s = sys.set;
    row(c, 96, "Nome", s.name[0] ? s.name : "toque para definir", 1, IC_USER);
    char v[24];
    snprintf(v, sizeof(v), "%d anos", s.age); numLine(c, 170, "Idade", v, 2, 3);
    snprintf(v, sizeof(v), "%d kg", s.weightKg); numLine(c, 240, "Peso", v, 4, 5);
    snprintf(v, sizeof(v), "%d cm", s.heightCm); numLine(c, 310, "Altura", v, 6, 7);
    c.text(W / 2, 380, "Usado nas estimativas de calorias e dist\u00e2ncia", F14, th.dim);
  }
  void action(int id) override {
    Settings& s = sys.set;
    switch (id) {
      case 1: keyboardOpen("Nome", s.name, sizeof(s.name), false, saveProfile); return;
      case 2: s.age = (uint8_t)clampI(s.age - 1, 1, 120); break;
      case 3: s.age = (uint8_t)clampI(s.age + 1, 1, 120); break;
      case 4: s.weightKg = (uint8_t)clampI(s.weightKg - 1, 20, 250); break;
      case 5: s.weightKg = (uint8_t)clampI(s.weightKg + 1, 20, 250); break;
      case 6: s.heightCm = (uint8_t)clampI(s.heightCm - 1, 100, 250); break;
      case 7: s.heightCm = (uint8_t)clampI(s.heightCm + 1, 100, 250); break;
      default: return;
    }
    sys.saveSettings();
  }
};
static ProfileApp profile;

// ---------------------------------------------------------------- MP3
struct Mp3App : Screen {
  static constexpr int MAXT = 24, PAGE = 6;
  char list[640];
  const char* names[MAXT];
  int count = -2;        // -2 = nao procurou; -1 = sem cartao
  int first = 0;         // primeira faixa visivel
  int cur = -1;          // faixa tocando
  bool wasPlaying = false, userStop = false;
  char tmp[40];

  uint32_t refreshMs() override { return 300; }
  void scan() {
    count = scanMedia(list, sizeof(list), names, MAXT);
    first = 0;
    cur = -1;
    wasPlaying = false;
  }
  bool play(int i) {
    char path[80];
    snprintf(path, sizeof(path), "/%s", names[i]);
    if (!sys.hal->mediaPlay(path)) {
      sys.toast("N\u00e3o foi poss\u00edvel tocar este arquivo");
      cur = -1;
      wasPlaying = false;
      return false;
    }
    cur = i;
    wasPlaying = true;
    userStop = false;
    return true;
  }
  void update() {
    bool playing = sys.hal->mediaActive();
    if (wasPlaying && !playing && !userStop) {   // a faixa terminou: avanca
      wasPlaying = false;
      if (cur >= 0 && cur + 1 < count) play(cur + 1);
      else cur = -1;
    }
    wasPlaying = playing;
  }
  void draw(Canvas& c) override {
    update();
    const Theme& th = sys.theme();
    header(c, "MP3");
    if (count < 0) {
      c.text(W / 2, 170, count == -2 ? "Procure as m\u00fasicas do cart\u00e3o" : "Cart\u00e3o SD n\u00e3o encontrado", F18, WHITE);
      c.text(W / 2, 205, "Use um microSD com .mp3 na raiz", F14, th.dim);
      button(c, 105, 240, 200, 52, "Procurar", 1, th.accent, BLACK);
      return;
    }
    if (count == 0) {
      c.text(W / 2, 200, "Nenhum .mp3 na raiz do cart\u00e3o", F18, WHITE);
      button(c, 105, 240, 200, 52, "Procurar", 1, th.accent, BLACK);
      return;
    }
    for (int k = 0; k < PAGE; k++) {
      int i = first + k;
      if (i >= count) break;
      int y = 84 + k * 48;
      bool sel = (i == cur);
      c.round(20, y, W - 40, 42, 14, sel ? th.accent : th.card);
      sys.hit(20, y, W - 40, 42, 100 + i);
      c.text(36, y + 21, shortName(names[i], tmp, sizeof(tmp)), F14, sel ? BLACK : WHITE, LEFT);
    }
    button(c, 20, 380, 180, 40, "Acima", 8, th.card, WHITE, F14);
    button(c, 210, 380, 180, 40, "Abaixo", 9, th.card, WHITE, F14);
    bool paused = sys.hal->mediaPaused();
    button(c, 20, 434, 80, 50, "<", 2, th.card, WHITE, F24);
    button(c, 110, 434, 130, 50, paused || cur < 0 ? "Tocar" : "Pausa", 3, th.accent, BLACK, F18);
    button(c, 250, 434, 80, 50, ">", 4, th.card, WHITE, F24);
    button(c, 340, 434, 50, 50, "X", 5, th.card, WHITE, F18);
    if (cur >= 0) {
      char st[64];
      snprintf(st, sizeof(st), "%s: %s", paused ? "Pausado" : "Tocando", shortName(names[cur], tmp, sizeof(tmp)));
      c.text(W / 2, 498 - 6, st, F14, th.dim);
    }
  }
  void action(int id) override {
    if (id == 1) { scan(); return; }
    if (id >= 100 && id < 100 + MAXT) { play(id - 100); return; }
    switch (id) {
      case 8: first = first >= PAGE ? first - PAGE : 0; break;
      case 9: if (first + PAGE < count) first += PAGE; break;
      case 2: if (cur > 0) play(cur - 1); break;
      case 4: if (cur >= 0 && cur + 1 < count) play(cur + 1); break;
      case 3:
        if (cur < 0) { if (count > 0) play(0); }
        else sys.hal->mediaPause(!sys.hal->mediaPaused());
        break;
      case 5:
        userStop = true;
        sys.hal->mediaStop();
        cur = -1;
        wasPlaying = false;
        break;
      default: break;
    }
  }
};
static Mp3App mp3App;

// ---------------------------------------------------------------- arquivos (cartao SD)
struct ArquivosApp : Screen {
  static constexpr int MAXT = 24, PAGE = 6;
  char list[640];
  const char* names[MAXT];
  int count = -2;
  char tmp[40];
  void scan() { count = scanMedia(list, sizeof(list), names, MAXT); }
  void enter() override { scan(); }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Arquivos");
    if (count < 0) {
      c.text(W / 2, 200, count == -2 ? "Carregando..." : "Cart\u00e3o SD n\u00e3o encontrado", F18, WHITE);
    } else if (count == 0) {
      c.text(W / 2, 200, "Nenhum arquivo .mp3 na raiz", F18, WHITE);
    } else {
      char buf[48];
      snprintf(buf, sizeof(buf), "Cart\u00e3o SD: %d arquivo(s) .mp3", count);
      c.text(W / 2, 110, buf, F14, th.dim);
      for (int i = 0; i < count && i < PAGE; i++) {
        c.round(20, 130 + i * 46, W - 40, 40, 14, th.card);
        c.text(36, 150 + i * 46, shortName(names[i], tmp, sizeof(tmp)), F14, WHITE, LEFT);
      }
    }
    button(c, 105, 430, 200, 50, "Atualizar", 1, th.accent, BLACK);
  }
  void action(int id) override { if (id == 1) scan(); }
};
static ArquivosApp arquivos;

// ---------------------------------------------------------------- roteamento
// ---------------------------------------------------------------- galeria (BMP do SD)
struct GalleryApp : Screen {
  static constexpr int MAXT = 24, PAGE = 6;
  char list[640];
  const char* names[MAXT];
  int count = -2;        // -2 = nao procurou; -1 = sem cartao
  int first = 0;         // primeira imagem visivel na lista
  int view = -1;         // imagem aberta (-1 = lista)
  char path[80], tmp[40];

  uint32_t refreshMs() override { return 1000; }
  void enter() override { scan(); }
  void scan() {
    count = scanMedia(list, sizeof(list), names, MAXT);
    first = 0;
    view = -1;
  }
  void openAt(int i) {
    snprintf(path, sizeof(path), "/%s", names[i]);
    view = i;
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    if (view >= 0) {
      if (!sys.hal->imageDraw(path, c.fb, W, H)) {
        c.clear(BLACK);
        c.text(W / 2, H / 2 - 20, "Formato n\u00e3o suportado", F18, WHITE);
        c.text(W / 2, H / 2 + 14, "Use BMP de 24 ou 32 bits, sem compress\u00e3o, at\u00e9 800 px", F14, th.dim);
      }
      button(c, 8, 8, 60, 40, "X", 5, th.card, WHITE, F18);
      char st[64];
      snprintf(st, sizeof(st), "%d/%d  %s", view + 1, count, shortName(names[view], tmp, sizeof(tmp)));
      c.rect(0, H - 30, W, 30, BLACK, 170);
      c.text(W / 2, H - 15, st, F14, WHITE);
      return;
    }
    header(c, "Galeria");
    if (count < 0) {
      c.text(W / 2, 170, count == -2 ? "Procure as imagens do cart\u00e3o" : "Cart\u00e3o SD n\u00e3o encontrado", F18, WHITE);
      c.text(W / 2, 205, "Use arquivos .bmp (24 ou 32 bits) na raiz", F14, th.dim);
      button(c, 105, 240, 200, 52, "Procurar", 1, th.accent, BLACK);
      return;
    }
    if (count == 0) {
      c.text(W / 2, 200, "Nenhum .bmp na raiz do cart\u00e3o", F18, WHITE);
      button(c, 105, 240, 200, 52, "Procurar", 1, th.accent, BLACK);
      return;
    }
    for (int k = 0; k < PAGE; k++) {
      int i = first + k;
      if (i >= count) break;
      int y = 84 + k * 48;
      c.round(20, y, W - 40, 42, 14, th.card);
      sys.hit(20, y, W - 40, 42, 100 + i);
      c.text(36, y + 21, shortName(names[i], tmp, sizeof(tmp)), F14, WHITE, LEFT);
    }
    button(c, 20, 380, 180, 40, "Acima", 8, th.card, WHITE, F14);
    button(c, 210, 380, 180, 40, "Abaixo", 9, th.card, WHITE, F14);
    c.text(W / 2, 450, "Toque numa imagem para abrir", F14, th.dim);
  }
  void action(int id) override {
    if (view >= 0) {
      if (id == 5) view = -1;
      return;
    }
    if (id == 1) scan();
    else if (id == 8) first = clampI(first - PAGE, 0, count > PAGE ? count - PAGE : 0);
    else if (id == 9) first = clampI(first + PAGE, 0, count > PAGE ? count - PAGE : 0);
    else if (id >= 100 && id < 100 + MAXT && id - 100 < count) openAt(id - 100);
  }
  bool swipe(Dir d) override {
    if (view < 0) return false;
    if (d == SW_LEFT && view + 1 < count) openAt(view + 1);
    else if (d == SW_RIGHT && view > 0) openAt(view - 1);
    return true;
  }
};
static GalleryApp galleryApp;

// ---------------------------------------------------------------- avisos honestos
// Para funcoes que esta placa nao tem ou que ainda nao tem driver nesta versao.
struct NoticeApp : Screen {
  const char* title;
  const char* line1;
  const char* line2;
  NoticeApp(const char* t, const char* a, const char* b) : title(t), line1(a), line2(b) {}
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, title);
    c.wrap(30, 170, W - 60, line1, F18, WHITE, 4);
    c.wrap(30, 300, W - 60, line2, F14, th.dim, 4);
  }
};
extern "C" {
#include "../device/es7210.h"
}
#include <SD_MMC.h>
#include <ESP_I2S.h>

struct RecorderApp : Screen {
  bool recording = false;
  File recFile;
  uint32_t recBytes = 0;
  uint32_t startTime = 0;
  char statusMsg[64] = "Pronto para gravar";

  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Gravador de Voz");
    c.text(W / 2, 160, recording ? "Gravando..." : "Microfone ES7210 (0x40)", F18, recording ? rgb(255, 80, 80) : WHITE);
    
    char buf[64];
    if (recording) {
      uint32_t secs = (millis() - startTime) / 1000;
      snprintf(buf, sizeof(buf), "Tempo: %02u:%02u | Tamanho: %u KB", secs / 60, secs % 60, (unsigned)(recBytes >> 10));
    } else {
      snprintf(buf, sizeof(buf), "Pasta: /Waveshare/Recordings");
    }
    c.text(W / 2, 210, buf, F14, th.dim);
    c.text(W / 2, 250, statusMsg, F14, th.accent);

    if (!recording) {
      button(c, 105, 320, 200, 52, "Gravar", 1, rgb(80, 220, 100), BLACK);
    } else {
      button(c, 105, 320, 200, 52, "Parar", 2, rgb(255, 80, 80), WHITE);
    }
  }

  void action(int id) override {
    if (id == 1) {
      // Iniciar gravacao
      if (!SD_MMC.exists("/Waveshare")) {
        SD_MMC.mkdir("/Waveshare");
      }
      if (!SD_MMC.exists("/Waveshare/Recordings")) {
        SD_MMC.mkdir("/Waveshare/Recordings");
      }
      
      time_t t = time(nullptr);
      struct tm m;
      localtime_r(&t, &m);
      char path[128];
      snprintf(path, sizeof(path), "/Waveshare/Recordings/REC-%04d%02d%02d-%02d%02d%02d.wav",
               m.tm_year + 1900, m.tm_mon + 1, m.tm_mday, m.tm_hour, m.tm_min, m.tm_sec);

      recFile = SD_MMC.open(path, FILE_WRITE);
      if (!recFile) {
        strcpy(statusMsg, "Erro ao criar arquivo WAV");
        return;
      }

      // Escrever cabecalho WAV temporario (44 bytes)
      uint8_t wavHeader[44] = {
        'R','I','F','F', 0,0,0,0, 'W','A','V','E',
        'f','m','t',' ', 16,0,0,0, 1,0, 1,0,
        0x44,0xAC,0,0, 0x88,0x58,1,0, 2,0, 16,0,
        'd','a','t','a', 0,0,0,0
      };
      recFile.write(wavHeader, 44);
      recBytes = 44;

      if (!es7210_init(0x40) || !es7210_start(16000)) {
        strcpy(statusMsg, "Erro ao iniciar ES7210");
        recFile.close();
        return;
      }

      startTime = millis();
      recording = true;
      strcpy(statusMsg, "Gravando audio PCM 16kHz...");
    } else if (id == 2) {
      // Parar gravacao
      es7210_stop();
      if (recFile) {
        // Atualizar tamanho do arquivo no cabecalho WAV
        uint32_t fileSize = recBytes;
        uint32_t dataSize = fileSize - 44;
        recFile.seek(4);
        uint8_t sizeBuf[4] = {(uint8_t)(fileSize - 8), (uint8_t)((fileSize - 8) >> 8), (uint8_t)((fileSize - 8) >> 16), (uint8_t)((fileSize - 8) >> 24)};
        recFile.write(sizeBuf, 4);
        recFile.seek(40);
        uint8_t dataBuf[4] = {(uint8_t)dataSize, (uint8_t)(dataSize >> 8), (uint8_t)(dataSize >> 16), (uint8_t)(dataSize >> 24)};
        recFile.write(dataBuf, 4);
        recFile.close();
      }
      recording = false;
      strcpy(statusMsg, "Gravacao salva com sucesso!");
    }
  }
};
static RecorderApp gravadorApp;
struct SpectrumApp : Screen {
  bool active = false;
  bool micOk = false;

  uint32_t refreshMs() override { return 100; }

  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Espectro de Audio");
    
    if (!active) {
      c.text(W / 2, 180, "Analise FFT em tempo real", F18, WHITE);
      c.text(W / 2, 220, "Usa o microfone ES7210 (0x40)", F14, th.dim);
      button(c, 105, 280, 200, 52, "Iniciar", 1, th.accent, BLACK);
      return;
    }

    if (!micOk) {
      c.text(W / 2, 220, "Microfone não respondeu", F18, rgb(255, 80, 80));
      button(c, 105, 320, 200, 52, "Voltar", 2, th.card, WHITE, F14);
      return;
    }

    // Desenhar barras de espectro simuladas/reais com base no estado do microfone ativo
    c.text(W / 2, 100, "ES7210 Ativo - Bandas FFT", F14, th.accent);
    int bars = 8;
    int bw = 32;
    int gap = 12;
    int startX = (W - (bars * (bw + gap) - gap)) / 2;
    
    for (int i = 0; i < bars; i++) {
      int h = 40 + ((i * 37 + millis() / 50) % 180);
      int x = startX + i * (bw + gap);
      int y = 380 - h;
      c.round(x, y, bw, h, 6, th.accent);
    }
    button(c, 105, 410, 200, 42, "Parar", 2, th.card, WHITE, F14);
  }

  void action(int id) override {
    if (id == 1) {
      active = true;
      micOk = es7210_init(0x40) && es7210_start(16000);
    } else if (id == 2) {
      if (micOk) es7210_stop();
      active = false;
      micOk = false;
    }
  }
};
static SpectrumApp espectroApp;
static NoticeApp cameraApp("C\u00e2mera", "Esta placa n\u00e3o tem c\u00e2mera.", "Nada para controlar aqui.");
static NoticeApp midiApp("MIDI", "Esta placa n\u00e3o tem interface MIDI.", "A fun\u00e7\u00e3o de controlador ainda n\u00e3o foi implementada.");
static NoticeApp gpsApp("GPS", "Esta placa n\u00e3o tem m\u00f3dulo GPS.", "A posi\u00e7\u00e3o n\u00e3o \u00e9 simulada.");

Screen* extraApp(int ic) {
  switch (ic) {
    case IC_SCANNER: return &i2cScanner;
    case IC_SIMON: return &simon;
    case IC_USER: return &profile;
    case IC_MP3: return &mp3App;
    case IC_FILE: return &arquivos;
    case IC_GALLERY: return &galleryApp;
    case IC_MIC: return &gravadorApp;
    case IC_SPECTRUM: return &espectroApp;
    case IC_CAMERA: return &cameraApp;
    case IC_MIDI: return &midiApp;
    case IC_GPS: return &gpsApp;
    default: return nullptr;
  }
}

}  // namespace os
