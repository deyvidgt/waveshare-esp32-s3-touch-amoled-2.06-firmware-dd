// Telas do sistema: mostrador, seletor, AOD, central de controle, notificacoes, widgets, lancador, alertas e teclado.
#include "system.h"

namespace os {

Screen* utilApp(int icon);
Screen* gameApp(int icon);

Screen* appScreen(int ic) {
  if (ic == IC_GEAR) return &settingsScreen;
  if (ic == IC_GAME) return &gamesScreen;
  if (ic == IC_BELL) return &notesScreen;
  Screen* s = utilApp(ic);
  return s ? s : gameApp(ic);
}

struct FaceScreen : Screen {
  uint32_t refreshMs() override { return faceRefresh(sys.set.face); }
  void draw(Canvas& c) override {
    drawFace(c, sys.set.face);
    if (sys.noteCount) c.circle(W / 2, H - 14, 6, sys.theme().accent);
  }
  void action(int id) override { if (id >= 100) sys.push(appScreen(id - 100), FROM_BOTTOM); }
  void longPress(int) override { sys.beep(1200, 60); sys.push(&facePicker, NONE); }
  bool swipe(Dir d) override {
    if (d == SW_DOWN) sys.push(&controlScreen, FROM_TOP);
    else if (d == SW_UP) sys.push(&notesScreen, FROM_BOTTOM);
    else if (d == SW_LEFT) sys.push(&widgetScreen, FROM_RIGHT);
    else sys.push(&launcherScreen, FROM_LEFT);
    return true;
  }
};

struct FacePicker : Screen {
  int sel = 0;
  uint16_t* tmp = nullptr;
  void enter() override { sel = sys.set.face; }
  uint32_t refreshMs() override { return 200; }
  void draw(Canvas& c) override {
    if (!tmp) tmp = (uint16_t*)sys.hal->alloc(W * H * 2);
    Canvas t;
    t.fb = tmp;
    t.clear();
    drawFace(t, sel);
    sys.hit(0, 0, 0, 0, ID_NONE);
    // miniatura a 2/3 do tamanho (media de 2x2 para suavizar)
    const int tw = W * 2 / 3, th = H * 2 / 3, ox = (W - tw) / 2, oy = 72;
    for (int y = 0; y < th; y++)
      for (int x = 0; x < tw; x++) {
        int sx = x * 3 / 2, sy = y * 3 / 2;
        uint16_t p = mix(tmp[sy * W + sx], tmp[sy * W + (sx + 1 < W ? sx + 1 : sx)], 128);
        uint16_t q = mix(tmp[(sy + 1 < H ? sy + 1 : sy) * W + sx], tmp[(sy + 1 < H ? sy + 1 : sy) * W + (sx + 1 < W ? sx + 1 : sx)], 128);
        c.fb[(y + oy) * W + x + ox] = mix(p, q, 128);
      }
    c.frame(ox - 8, oy - 8, tw + 16, th + 16, 40, 3, sys.theme().accent);
    c.text(W / 2, 36, FACE_NAMES[sel], F24, WHITE);
    c.text(24, 240, "<", F34, sys.theme().dim);
    c.text(W - 24, 240, ">", F34, sys.theme().dim);
    sys.hit(0, 80, ox, th - 16, 1);
    sys.hit(W - ox, 80, ox, th - 16, 2);
    sys.hit(ox, oy, tw, th, 3);
    button(c, 105, 434, 200, 52, "Usar este", 3, sys.theme().accent, BLACK);
  }
  void action(int id) override {
    if (id == 1) sel = (sel + FACE_COUNT - 1) % FACE_COUNT;
    if (id == 2) sel = (sel + 1) % FACE_COUNT;
    if (id == 3) { sys.set.face = sel; sys.saveSettings(); sys.pop(NONE); }
  }
  bool swipe(Dir d) override {
    if (d == SW_LEFT) action(2);
    else if (d == SW_RIGHT) action(1);
    else sys.pop(NONE);
    sys.redraw();
    return true;
  }
};

struct AodScreen : Screen {
  uint32_t refreshMs() override { return 5000; }
  void draw(Canvas& c) override {
    DateTime t = sys.hal->now();
    char tm[8];
    formatTime(tm, sizeof(tm), t.hour, t.min);
    int shift = (t.min % 7) * 4 - 12;   // deslocamento anti burn-in
    c.text(W / 2 + shift, H / 2 + shift * 2, tm, F120, rgb(120, 124, 136));
  }
};

struct ControlScreen : Screen {
  bool dragging = false;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    int b = sys.hal->battery();
    char s[48];
    DateTime t = sys.hal->now();
    formatTime(s, sizeof(s), t.hour, t.min);
    c.text(40, 40, s, F24, WHITE, LEFT);
    batteryGlyph(c, W - 80, 30, b, sys.hal->charging());
    if (b >= 0) snprintf(s, sizeof(s), "%d%%", b); else strcpy(s, "sem leitura");
    c.text(W - 90, 40, s, F18, th.dim, RIGHT);
    struct T { const char* l; int ic; bool on; };
    T tiles[6] = {{"Wi-Fi", IC_WIFI, sys.set.wifi}, {"Bluetooth", IC_BT, sys.set.ble}, {"N\u00e3o perturbe", IC_MOON, sys.set.dnd},
                  {"Lanterna", IC_TORCH, false}, {"Sempre ativo", IC_CLOCK, sys.set.aod}, {"Ajustes", IC_GEAR, false}};
    for (int i = 0; i < 6; i++) {
      int x = 24 + (i % 3) * 124, y = 76 + (i / 3) * 120;
      c.circle(x + 57, y + 42, 42, tiles[i].on ? th.accent : th.card);
      icon(c, tiles[i].ic, x + 57, y + 42, 38, tiles[i].on ? BLACK : WHITE);
      c.text(x + 57, y + 101, tiles[i].l, F14, th.dim);
      sys.hit(x, y, 114, 116, i);
    }
    c.text(32, 334, "Brilho", F18, WHITE, LEFT);
    c.round(28, 354, W - 56, 62, 31, th.card);
    c.round(28, 354, 62 + (W - 118) * (sys.set.brightness - 5) / 95, 62, 31, th.accent);
    icon(c, IC_SUN, 60, 385, 28, BLACK);
    button(c, 130, 436, 150, 46, "Fechar", ID_BACK, th.card);
  }
  bool grab(int, int y) override { return dragging = (y >= 350 && y < 424); }
  void touch(int x, int, bool down) override {
    int v = 5 + (x - 59) * 95 / (W - 118);
    sys.set.brightness = v < 5 ? 5 : v > 100 ? 100 : v;
    sys.hal->brightness(sys.set.brightness);
    if (!down) sys.saveSettings();
  }
  void action(int id) override {
    if (id == 0) { sys.set.wifi = !sys.set.wifi; sys.applyRadio(); if (sys.set.wifi && !sys.set.ssid[0]) sys.toast("Escolha a rede em Ajustes"); }
    if (id == 1) { sys.set.ble = !sys.set.ble; sys.applyRadio(); }
    if (id == 2) sys.set.dnd = !sys.set.dnd;
    if (id == 3) { sys.replace(appScreen(IC_TORCH)); return; }
    if (id == 4) sys.set.aod = !sys.set.aod;
    if (id == 5) { sys.replace(&settingsScreen); return; }
    sys.saveSettings();
  }
  bool swipe(Dir d) override { if (d == SW_UP) sys.pop(FROM_BOTTOM); return d == SW_UP; }
};

struct NotesScreen : Screen {
  const char* getAppIconEmoji(const char* app) {
    if (!app) return "🔔";
    String a = String(app);
    a.toLowerCase();
    if (a.indexOf("whatsapp") >= 0) return "🟢";
    if (a.indexOf("instagram") >= 0) return "🟣";
    if (a.indexOf("tiktok") >= 0) return "⚫";
    if (a.indexOf("facebook") >= 0) return "🔵";
    if (a.indexOf("messenger") >= 0) return "💬";
    if (a.indexOf("telegram") >= 0) return "✈️";
    if (a.indexOf("twitter") >= 0 || a.indexOf("x") >= 0) return "🩵";
    if (a.indexOf("gmail") >= 0 || a.indexOf("mail") >= 0) return "✉️";
    if (a.indexOf("call") >= 0 || a.indexOf("telefone") >= 0) return "📞";
    return "🔔";
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    if (!sys.noteCount) {
      icon(c, IC_BELL, W / 2, 210, 90, th.dim);
      c.text(W / 2, 300, "Nenhuma notifica\u00e7\u00e3o", F24, WHITE);
      c.text(W / 2, 340, sys.hal->bleConnected() ? "Celular conectado" : "Celular desconectado", F14, th.dim);
      header(c, "Avisos");
      return;
    }
    int y = 80 - scroll;
    for (int i = 0; i < sys.noteCount; i++) {
      Note& n = sys.notes[i];
      c.round(16, y, W - 32, 148, 28, th.card);
      char s[48], tm[8];
      formatTime(tm, sizeof(tm), n.hour, n.min);
      snprintf(s, sizeof(s), "%s  %s \u2022 %s", getAppIconEmoji(n.app), n.app, tm);
      c.text(36, y + 24, s, F14, th.accent, LEFT);
      int cx1 = c.cx1;
      c.cx1 = W - 30;
      c.text(36, y + 56, n.title, F18, WHITE, LEFT);
      c.cx1 = cx1;
      c.wrap(36, y + 88, W - 72, n.body, F14, th.dim, 3);
      y += 158;
    }
    button(c, 105, y + 4, 200, 52, "Limpar tudo", 1, th.card);
    maxScroll = y + scroll + 80 - H;
    if (maxScroll < 0) maxScroll = 0;
    header(c, "Avisos");
  }
  void action(int id) override { if (id == 1) sys.clearNotes(); }
  bool swipe(Dir d) override { if (d == SW_DOWN) sys.pop(FROM_TOP); return d == SW_DOWN; }
};

struct WidgetScreen : Screen {
  int page = 0;
  void enter() override { page = 0; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    char s[48];
    DateTime t = sys.hal->now();
    if (page == 0) {
      header(c, "Atividade", false);
      float f = sys.set.goal ? sys.act.steps / (float)sys.set.goal : 0;
      c.ring(W / 2, 230, 130, 26, th.card);
      if (f > 0) c.arc(W / 2, 230, 130, 26, 0, 360 * (f > 1 ? 1 : f), th.accent);
      if (sys.imuOk) snprintf(s, sizeof(s), "%u", (unsigned)sys.act.steps); else strcpy(s, "--");
      c.text(W / 2, 222, s, F64, WHITE);
      snprintf(s, sizeof(s), "de %u passos", sys.set.goal);
      c.text(W / 2, 272, s, F14, th.dim);
      snprintf(s, sizeof(s), "~%.2f km   ~%u kcal", sys.km(), (unsigned)sys.kcal());
      c.text(W / 2, 400, s, F24, WHITE);
      sys.hit(0, 80, W, 340, 100 + IC_STEPS);
    } else if (page == 1) {
      header(c, "Tempo", false);
      const Weather& w = sys.hal->weather();
      if (w.valid) {
        icon(c, w.code <= 1 ? IC_SUN : IC_WEATHER, W / 2, 160, 100, rgb(255, 200, 80));
        snprintf(s, sizeof(s), "%.0f\u00b0", w.temp);
        c.text(W / 2, 270, s, F120, WHITE);
        c.text(W / 2, 370, w.city, F24, th.dim);
      } else {
        icon(c, IC_WEATHER, W / 2, 200, 100, th.dim);
        c.text(W / 2, 300, "Sem dados do tempo", F24, WHITE);
        c.text(W / 2, 340, "Toque para atualizar", F14, th.dim);
      }
      sys.hit(0, 80, W, 340, 100 + IC_WEATHER);
    } else {
      header(c, "Agenda", false);
      snprintf(s, sizeof(s), "%d", t.day);
      c.text(W / 2, 180, s, F120, th.accent);
      c.text(W / 2, 270, WEEKDAYS[t.wday % 7], F34, WHITE);
      snprintf(s, sizeof(s), "%s de %d", MONTHS[(t.month + 11) % 12], t.year);
      c.text(W / 2, 320, s, F24, th.dim);
      char al[40] = "Nenhum alarme ativo";
      for (int i = 0; i < MAX_ALARMS; i++)
        if (sys.alarms[i].on) {
          char tm[8];
          formatTime(tm, sizeof(tm), sys.alarms[i].hour, sys.alarms[i].min);
          snprintf(al, sizeof(al), "Alarme %s", tm);
          break;
        }
      c.text(W / 2, 390, al, F18, WHITE);
      sys.hit(0, 80, W, 340, 100 + IC_CALENDAR);
    }
    for (int i = 0; i < 3; i++) c.circle(W / 2 - 24 + i * 24, 468, i == page ? 6 : 4, i == page ? th.accent : th.dim);
  }
  void action(int id) override { if (id >= 100) sys.push(appScreen(id - 100), FROM_BOTTOM); }
  bool swipe(Dir d) override {
    if (d == SW_LEFT && page < 2) page++;
    else if (d == SW_RIGHT && page > 0) page--;
    else if (d == SW_RIGHT) sys.pop(FROM_LEFT);
    sys.redraw();
    return true;
  }
};

struct AppEntry { const char* name; int icon; uint8_t r, g, b; };
static const AppEntry APPS[] = {
    {"Alarmes", IC_ALARM, 255, 150, 40}, {"Cron\u00f4metro", IC_STOPWATCH, 70, 200, 110}, {"Timer", IC_TIMER, 250, 90, 90},
    {"Atividade", IC_STEPS, 40, 190, 220}, {"Tempo", IC_WEATHER, 70, 130, 250}, {"Avisos", IC_BELL, 235, 70, 100},
    {"M\u00fasica", IC_MUSIC, 230, 60, 150}, {"Calend\u00e1rio", IC_CALENDAR, 150, 100, 240}, {"Calculadora", IC_CALC, 110, 115, 135},
    {"Jogos", IC_GAME, 120, 80, 230}, {"Lanterna", IC_TORCH, 225, 175, 30}, {"Foco", IC_FOCUS, 210, 80, 60},
    {"Respirar", IC_WIND, 50, 170, 170}, {"N\u00edvel", IC_LEVEL, 100, 160, 60}, {"Mundo", IC_WORLD, 40, 110, 200},
    {"Achar celular", IC_PHONE, 30, 160, 120}, {"Senhas", IC_LOCK, 200, 140, 40}, {"Conversor", IC_SUNNY, 60, 140, 200},
    {"Arquivos", IC_FILE, 180, 140, 60}, {"Vídeo", IC_VIDEO, 200, 60, 100},
    {"Gravador", IC_MIC, 220, 80, 80}, {"Espectro", IC_SPECTRUM, 80, 180, 220},
    {"Scanner I2C", IC_SCANNER, 60, 140, 200}, {"Desenho", IC_DRAW, 120, 80, 200}, {"MP3", IC_MP3, 230, 60, 150}, {"Galeria", IC_GALLERY, 150, 90, 200}, {"Perfil", IC_USER, 80, 120, 200}, {"Sobre", IC_INFO, 90, 120, 170}, {"Ajustes", IC_GEAR, 100, 104, 118}};
static const AppEntry GAMES[] = {
    {"2048", IC_2048, 230, 150, 50}, {"Cobrinha", IC_SNAKE, 60, 180, 80}, {"Tijolos", IC_BRICKS, 220, 80, 80},
    {"Voo", IC_BIRD, 60, 160, 230}, {"Mem\u00f3ria", IC_CARDS, 160, 90, 220}, {"Velha", IC_TICTAC, 40, 170, 160},
    {"Labirinto", IC_MAZE, 120, 130, 160}, {"Reflexo", IC_BOLT, 225, 185, 30}, {"Dados", IC_DICE, 210, 70, 130},
    {"Bichinho", IC_PET, 240, 120, 90}, {"Simon", IC_SIMON, 240, 80, 80}};

struct GridScreen : Screen {
  const char* title;
  const AppEntry* list;
  int count;
  GridScreen(const char* t, const AppEntry* l, int n) : title(t), list(l), count(n) {}
  int keep = 0;
  void enter() override { scroll = keep; }
  void leave() override { keep = scroll; }
  void draw(Canvas& c) override {
    for (int i = 0; i < count; i++) {
      int x = 14 + (i % 3) * 128, y = 84 + (i / 3) * 142 - scroll;
      if (y > H || y < -150) continue;
      const AppEntry& a = list[i];
      Color col = rgb(a.r, a.g, a.b);
      c.roundGrad(x + 17, y, 92, 92, 36, mix(col, WHITE, 45), mix(col, BLACK, 45));
      icon(c, a.icon, x + 63, y + 46, 46, WHITE);
      c.text(x + 63, y + 114, a.name, F14, WHITE);
      sys.hit(x, y - 6, 126, 138, a.icon);
    }
    maxScroll = 84 + ((count + 2) / 3) * 142 + 10 - H;
    if (maxScroll < 0) maxScroll = 0;
    header(c, title);
  }
  void action(int id) override { keep = scroll; sys.push(appScreen(id), FROM_RIGHT); }
};

// ---------------------------------------------------------------- alerta (alarme / timer / procurar)
struct RingScreen : Screen {
  char title[32] = "", sub[40] = "";
  bool alarm = false;
  uint32_t started = 0, lastTone = 0;
  uint32_t refreshMs() override { return 60; }
  bool keepAwake() override { return true; }
  void enter() override { started = sys.hal->ms(); lastTone = 0; }
  void tick(uint32_t) override {
    uint32_t n = sys.hal->ms();
    if (n - lastTone > 700) { lastTone = n; sys.hal->tone(1900, 250); }   // alarmes tocam mesmo em "nao perturbe"
    if (n - started > 60000) sys.pop(NONE);
  }
  void draw(Canvas& c) override {
    float p = (sys.hal->ms() % 1200) / 1200.0f;
    c.circle(W / 2, 170, 60 + p * 60, sys.theme().accent, (int)(120 * (1 - p)));
    c.circle(W / 2, 170, 62, sys.theme().accent);
    icon(c, IC_ALARM, W / 2, 170, 70, BLACK);
    c.text(W / 2, 290, title, F34, WHITE);
    c.text(W / 2, 334, sub, F24, sys.theme().dim);
    if (alarm) button(c, 40, 380, 160, 70, "Soneca 9 min", 2, sys.theme().card);
    button(c, alarm ? 210 : 105, 380, alarm ? 160 : 200, 70, "Parar", 1, rgb(230, 60, 70));
  }
  void action(int id) override {
    if (id == 2) {
      sys.tmRun = true;
      sys.tmTotal = 9 * 60000;
      sys.tmEnd = sys.hal->ms() + sys.tmTotal;
      sys.toast("Soneca de 9 minutos");
    }
    sys.pop(NONE);
  }
  bool swipe(Dir) override { return true; }
};

// ---------------------------------------------------------------- teclado
static struct KeyboardScreen : Screen {
  const char* title = "";
  char* target = nullptr;
  size_t size = 0;
  bool secret = false;
  void (*done)() = nullptr;
  char buf[70] = "";
  int mode = 0;   // 0 abc, 1 ABC, 2 123, 3 acentos
  const char* rows(int r) {
    static const char* K[4][3] = {
        {"q w e r t y u i o p", "a s d f g h j k l", "z x c v b n m"},
        {"Q W E R T Y U I O P", "A S D F G H J K L", "Z X C V B N M"},
        {"1 2 3 4 5 6 7 8 9 0", "@ # $ _ & - + ( ) /", "* \" ' : ; ! ? . ,"},
        {"\u00e1 \u00e0 \u00e2 \u00e3 \u00e9 \u00ea \u00ed", "\u00f3 \u00f4 \u00f5 \u00fa \u00e7 \u00f1 \u00fc", "= % \\ | ~ ^ ` < >"}};
    return K[mode][r];
  }
  char keys[40][3];
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, title);
    c.round(20, 82, W - 40, 62, 22, th.card);
    char shown[80];
    if (secret) {
      size_t n = strlen(buf);
      for (size_t i = 0; i < n; i++) shown[i] = i + 1 == n ? buf[i] : '*';
      shown[n] = 0;
    } else strcpy(shown, buf);
    c.clip(30, 82, W - 60, 62);
    int w = c.textW(shown, F24);
    c.text(w > W - 90 ? W - 44 - w : 40, 113, shown, F24, WHITE, LEFT);
    c.noClip();
    int k = 0;
    for (int r = 0; r < 3; r++) {
      const char* p = rows(r);
      int n = 0;
      for (const char* q = p; *q;) { while (*q && *q != ' ') q++; n++; if (*q) q++; }
      int kw = (W - 12) / (n < 10 ? (n < 8 ? 8 : n) : 10), x = (W - n * kw) / 2, y = 164 + r * 70;
      while (*p) {
        int l = 0;
        while (*p && *p != ' ' && l < 2) keys[k][l++] = *p++;
        keys[k][l] = 0;
        if (*p == ' ') p++;
        c.round(x + 2, y, kw - 4, 62, 10, th.card);
        c.text(x + kw / 2, y + 31, keys[k], F24, WHITE);
        sys.hit(x, y - 3, kw, 68, 10 + k);
        x += kw;
        k++;
      }
    }
    button(c, 8, 378, 92, 56, mode == 1 ? "abc" : "ABC", 1, th.card);
    button(c, 106, 378, 92, 56, mode == 2 ? "abc" : "123", 2, th.card);
    button(c, 204, 378, 92, 56, "\u00e1\u00e7", 3, th.card);
    button(c, 302, 378, 100, 56, "Apagar", 4, th.card, WHITE, F14);
    button(c, 40, 440, 200, 52, "espa\u00e7o", 5, th.card);
    button(c, 250, 440, 120, 52, "OK", 6, th.accent, BLACK);
  }
  void append(const char* s) { if (strlen(buf) + strlen(s) < size && strlen(buf) + strlen(s) < sizeof(buf)) strcat(buf, s); }
  void action(int id) override {
    if (id >= 10) append(keys[id - 10]);
    else if (id == 1) mode = mode == 1 ? 0 : 1;
    else if (id == 2) mode = mode == 2 ? 0 : 2;
    else if (id == 3) mode = mode == 3 ? 0 : 3;
    else if (id == 4) {
      size_t n = strlen(buf);
      while (n && ((buf[n - 1] & 0xC0) == 0x80)) n--;
      if (n) n--;
      buf[n] = 0;
    } else if (id == 5) append(" ");
    else if (id == 6) {
      snprintf(target, size, "%s", buf);
      sys.pop();
      if (done) done();
    }
  }
  bool swipe(Dir) override { return true; }
} keyboard;

void keyboardOpen(const char* title, char* target, size_t size, bool secret, void (*done)()) {
  keyboard.title = title;
  keyboard.target = target;
  keyboard.size = size;
  keyboard.secret = secret;
  keyboard.done = done;
  keyboard.mode = 0;
  snprintf(keyboard.buf, sizeof(keyboard.buf), "%s", target);
  sys.push(&keyboard);
}

struct BootAnimScreenScreen : Screen {
  uint32_t start = 0;
  float angle = 0;
  uint32_t refreshMs() override { return 30; }
  bool keepAwake() override { return true; }
  void enter() override { start = sys.hal->ms(); angle = 0; }
  void tick(uint32_t) override {
    angle += 0.08f;
    if (sys.hal->ms() - start > 2200) {
      sys.pop(NONE);
    }
  }
  void draw(Canvas& c) override {
    c.clear(0);
    c.text(W / 2, 190, "SMARTWATCH OS", F24, WHITE);
    c.text(W / 2, 235, "Inicializando sistema...", F14, sys.theme().dim);
    int cx = W / 2, cy = 320;
    for (int i = 0; i < 5; i++) {
      float a = angle + i * (6.283f / 5.0f);
      int x = cx + (int)(cosf(a) * 24), y = cy + (int)(sinf(a) * 24);
      c.circle(x, y, i == 0 ? 5 : 3, i == 0 ? sys.theme().accent : sys.theme().dim);
    }
  }
  bool swipe(Dir) override { return true; }
} bootAnimScreenInst;

Screen& bootAnimScreen = bootAnimScreenInst;

static FaceScreen faceS;
static FacePicker pickS;
static AodScreen aodS;
static ControlScreen ctrlS;
static NotesScreen notesS;
static WidgetScreen widgetS;
static GridScreen launchS("Apps", APPS, sizeof(APPS) / sizeof(APPS[0]));
static GridScreen gamesS("Jogos", GAMES, sizeof(GAMES) / sizeof(GAMES[0]));
static RingScreen ringS;
Screen &faceScreen = faceS, &facePicker = pickS, &aodScreen = aodS, &controlScreen = ctrlS, &notesScreen = notesS,
       &widgetScreen = widgetS, &launcherScreen = launchS, &gamesScreen = gamesS, &ringScreen = ringS;

void ringStart(const char* title, const char* sub, bool isAlarm) {
  snprintf(ringS.title, sizeof(ringS.title), "%s", title);
  snprintf(ringS.sub, sizeof(ringS.sub), "%s", sub);
  ringS.alarm = isAlarm;
  sys.wake();
  sys.push(&ringS, NONE);
}

}  // namespace os
