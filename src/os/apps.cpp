// Apps utilitarios.
#include "system.h"
#include <stdlib.h>

namespace os {

// ---------------------------------------------------------------- alarmes
struct AlarmEdit : Screen {
  int idx = 0;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    Alarm& a = sys.alarms[idx];
    header(c, "Editar alarme");
    char s[4];
    for (int k = 0; k < 2; k++) {
      int x = k ? 230 : 40;
      button(c, x, 82, 140, 54, "+", 1 + k * 2, th.card, WHITE, F34);
      snprintf(s, sizeof(s), "%02d", k ? a.min : a.hour);
      c.text(x + 70, 180, s, F64, WHITE);
      button(c, x, 224, 140, 54, "-", 2 + k * 2, th.card, WHITE, F34);
    }
    c.text(W / 2, 176, ":", F64, th.dim);
    static const char* D[7] = {"D", "S", "T", "Q", "Q", "S", "S"};
    for (int i = 0; i < 7; i++) {
      int x = 34 + i * 57;
      bool on = a.days & (1 << i);
      c.circle(x, 322, 25, on ? th.accent : th.card);
      c.text(x, 322, D[i], F18, on ? BLACK : WHITE);
      sys.hit(x - 28, 294, 56, 56, 10 + i);
    }
    c.text(W / 2, 372, a.days ? (a.days == 0x7F ? "Todos os dias" : a.days == 0x3E ? "Dias \u00fateis" : "Repete nos dias marcados") : "Toca uma vez", F14, th.dim);
    button(c, 75, 406, 260, 62, "Salvar e ativar", 20, th.accent, BLACK);
  }
  void action(int id) override {
    Alarm& a = sys.alarms[idx];
    if (id == 1) a.hour = (a.hour + 1) % 24;
    if (id == 2) a.hour = (a.hour + 23) % 24;
    if (id == 3) a.min = (a.min + 1) % 60;
    if (id == 4) a.min = (a.min + 59) % 60;
    if (id >= 10 && id < 17) a.days ^= 1 << (id - 10);
    if (id == 20) { a.on = true; sys.saveAlarms(); sys.pop(); }
  }
  void longPress(int id) override {   // segurar avanca de 10 em 10 nos minutos
    Alarm& a = sys.alarms[idx];
    if (id == 3) a.min = (a.min + 10) % 60;
    if (id == 4) a.min = (a.min + 50) % 60;
  }
  void leave() override { sys.saveAlarms(); }
};
static AlarmEdit alarmEdit;

struct AlarmList : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    for (int i = 0; i < MAX_ALARMS; i++) {
      Alarm& a = sys.alarms[i];
      int y = 84 + i * 94 - scroll;
      c.round(16, y, W - 32, 84, 28, th.card);
      char s[8], d[40] = "";
      formatTime(s, sizeof(s), a.hour, a.min);
      c.text(36, y + 34, s, F34, a.on ? WHITE : th.dim, LEFT);
      if (!a.days) strcpy(d, "Uma vez");
      else if (a.days == 0x7F) strcpy(d, "Todos os dias");
      else for (int k = 0; k < 7; k++) if (a.days & (1 << k)) { strcat(d, WEEKDAYS_SHORT[k]); strcat(d, " "); }
      c.text(36, y + 65, d, F14, th.dim, LEFT);
      toggle(c, W - 100, y + 25, a.on);
      sys.hit(16, y, W - 150, 84, i);
      sys.hit(W - 130, y, 114, 84, 10 + i);
    }
    maxScroll = 84 + MAX_ALARMS * 94 - H + 10;
    header(c, "Alarmes");
  }
  void action(int id) override {
    if (id >= 10) { sys.alarms[id - 10].on = !sys.alarms[id - 10].on; sys.saveAlarms(); }
    else if (id >= 0) { alarmEdit.idx = id; sys.push(&alarmEdit); }
  }
} alarmList;

struct Stopwatch : Screen {
  uint32_t refreshMs() override { return sys.swRun ? 50 : 500; }
  bool keepAwake() override { return sys.swRun; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Cron\u00f4metro");
    uint32_t e = sys.swElapsed();
    char s[20];
    fmtDuration(s, sizeof(s), e, true);
    c.text(W / 2, 140, s, F64, WHITE);
    button(c, 30, 198, 165, 66, sys.swRun ? "Pausar" : "Iniciar", 1, sys.swRun ? rgb(235, 140, 40) : th.accent, BLACK, F24);
    button(c, 215, 198, 165, 66, sys.swRun ? "Volta" : "Zerar", 2, th.card, WHITE, F24);
    for (int i = sys.lapCount - 1, r = 0; i >= 0 && r < 5; i--, r++) {
      uint32_t prev = i ? sys.laps[i - 1] : 0;
      char a[20], l[40];
      fmtDuration(a, sizeof(a), sys.laps[i] - prev, true);
      snprintf(l, sizeof(l), "Volta %d", i + 1);
      c.text(50, 304 + r * 40, l, F18, th.dim, LEFT);
      c.text(W - 50, 304 + r * 40, a, F24, WHITE, RIGHT);
    }
  }
  void action(int id) override {
    if (id == 1) {
      if (sys.swRun) { sys.swAcc = sys.swElapsed(); sys.swRun = false; }
      else { sys.swStart = sys.hal->ms(); sys.swRun = true; }
    } else if (id == 2) {
      if (sys.swRun) { if (sys.lapCount < 20) sys.laps[sys.lapCount++] = sys.swElapsed(); }
      else { sys.swAcc = 0; sys.lapCount = 0; }
    }
  }
} stopwatch;

struct TimerApp : Screen {
  int mins = 5;
  uint32_t refreshMs() override { return sys.tmRun ? 100 : 500; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Temporizador");
    uint32_t left = sys.tmRemaining();
    char s[16];
    if (sys.tmRun || sys.tmLeft) {
      c.ring(W / 2, 230, 132, 18, th.card);
      if (sys.tmTotal) c.arc(W / 2, 230, 132, 18, 0, 360.0f * left / sys.tmTotal, th.accent);
      fmtDuration(s, sizeof(s), left + 999, false);
      c.text(W / 2, 230, s, F64, WHITE);
      button(c, 30, 404, 165, 66, sys.tmRun ? "Pausar" : "Continuar", 1, th.accent, BLACK, F24);
      button(c, 215, 404, 165, 66, "Cancelar", 2, th.card, WHITE, F24);
      return;
    }
    snprintf(s, sizeof(s), "%d", mins);
    c.text(W / 2, 140, s, F120, WHITE);
    c.text(W / 2, 222, "minutos", F18, th.dim);
    button(c, 24, 110, 76, 76, "-", 3, th.card, WHITE, F34);
    button(c, W - 100, 110, 76, 76, "+", 4, th.card, WHITE, F34);
    static const int P[6] = {1, 3, 5, 10, 15, 30};
    for (int i = 0; i < 6; i++) {
      snprintf(s, sizeof(s), "%d min", P[i]);
      button(c, 26 + (i % 3) * 122, 254 + (i / 3) * 70, 114, 60, s, 10 + P[i], th.card);
    }
    button(c, 105, 408, 200, 66, "Iniciar", 5, th.accent, BLACK, F24);
  }
  void action(int id) override {
    if (id == 1) {
      if (sys.tmRun) { sys.tmLeft = sys.tmRemaining(); sys.tmRun = false; }
      else { sys.tmEnd = sys.hal->ms() + sys.tmLeft; sys.tmRun = true; }
    }
    if (id == 2) { sys.tmRun = false; sys.tmLeft = 0; }
    if (id == 3 && mins > 1) mins--;
    if (id == 4 && mins < 180) mins++;
    if (id >= 10) mins = id - 10;
    if (id == 5) {
      sys.tmTotal = mins * 60000UL;
      sys.tmLeft = sys.tmTotal;
      sys.tmEnd = sys.hal->ms() + sys.tmTotal;
      sys.tmRun = true;
    }
  }
  void longPress(int id) override {
    if (id == 3) mins = mins > 10 ? mins - 10 : 1;
    if (id == 4) mins = mins < 170 ? mins + 10 : 180;
  }
} timerApp;

struct CalendarApp : Screen {
  int y = 2026, m = 1;
  void enter() override { DateTime t = sys.hal->now(); y = t.year > 0 ? t.year : 2000; m = (t.month >= 1 && t.month <= 12) ? t.month : 1; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Calend\u00e1rio");
    char s[32];
    snprintf(s, sizeof(s), "%s %d", MONTHS[m - 1], y);
    c.text(W / 2, 104, s, F24, th.accent);
    button(c, 20, 82, 56, 46, "<", 1, th.card);
    button(c, W - 76, 82, 56, 46, ">", 2, th.card);
    static const char* D[7] = {"D", "S", "T", "Q", "Q", "S", "S"};
    for (int i = 0; i < 7; i++) c.text(37 + i * 56, 158, D[i], F18, th.dim);
    DateTime t = sys.hal->now();
    int first = weekdayOf(y, m, 1), n = daysInMonth(y, m);
    for (int d = 1; d <= n; d++) {
      int p = first + d - 1, cx = 37 + (p % 7) * 56, cy = 205 + (p / 7) * 50;
      bool today = d == t.day && m == t.month && y == t.year;
      if (today) c.circle(cx, cy, 24, th.accent);
      snprintf(s, sizeof(s), "%d", d);
      c.text(cx, cy, s, F18, today ? BLACK : p % 7 == 0 ? rgb(255, 110, 110) : WHITE);
    }
  }
  void action(int id) override {
    if (id == 1 && --m < 1) { m = 12; y--; }
    if (id == 2 && ++m > 12) { m = 1; y++; }
  }
  bool swipe(Dir d) override {
    if (d == SW_UP) action(2);
    else if (d == SW_DOWN) action(1);
    else return false;
    sys.redraw();
    return true;
  }
} calendarApp;

struct Calculator : Screen {
  double acc = 0, cur = 0;
  char op = 0;
  char disp[24] = "0";
  bool fresh = true;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Calculadora");
    c.text(W - 34, 112, disp, strlen(disp) > 9 ? F34 : F64, WHITE, RIGHT);
    if (op) { char s[2] = {op, 0}; c.text(34, 112, s, F34, th.accent, LEFT); }
    static const char* K[20] = {"C", "+/-", "%", "/", "7", "8", "9", "x", "4", "5", "6", "-", "1", "2", "3", "+", "0", ".", "<", "="};
    for (int i = 0; i < 20; i++) {
      int x = 10 + (i % 4) * 99, y = 156 + (i / 4) * 68;
      bool isOp = i % 4 == 3, top = i < 3;
      button(c, x, y, 93, 62, K[i], i, isOp ? th.accent : top ? rgb(80, 84, 100) : th.card, isOp ? BLACK : WHITE, F24);
    }
  }
  void show(double v) {
    if (isnan(v) || isinf(v) || fabs(v) > 1e12) { strcpy(disp, "Erro"); return; }
    snprintf(disp, sizeof(disp), "%.10g", v);
  }
  double apply(double a, double b) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == 'x') return a * b;
    if (op == '/') return b == 0 ? NAN : a / b;
    return b;
  }
  void key(const char* k) {
    if (!strcmp(disp, "Erro") && strcmp(k, "C")) return;
    if ((k[0] >= '0' && k[0] <= '9') || k[0] == '.') {
      if (fresh) { strcpy(disp, k[0] == '.' ? "0." : k); fresh = false; }
      else if (k[0] == '.' && strchr(disp, '.')) return;
      else if (strlen(disp) < 11) { if (!strcmp(disp, "0") && k[0] != '.') strcpy(disp, k); else strcat(disp, k); }
      cur = atof(disp);
    } else if (!strcmp(k, "C")) { acc = cur = 0; op = 0; fresh = true; strcpy(disp, "0"); }
    else if (!strcmp(k, "+/-")) { cur = -atof(disp); show(cur); }
    else if (!strcmp(k, "%")) { cur = atof(disp) / 100; if (op == '+' || op == '-') cur *= acc; show(cur); fresh = true; }
    else if (!strcmp(k, "<")) { size_t n = strlen(disp); if (!fresh && n) { disp[n - 1] = 0; if (!disp[0] || !strcmp(disp, "-")) strcpy(disp, "0"); cur = atof(disp); } }
    else if (!strcmp(k, "=")) { if (op) { acc = apply(acc, atof(disp)); show(acc); op = 0; fresh = true; } }
    else { if (op && !fresh) { acc = apply(acc, atof(disp)); show(acc); } else acc = atof(disp); op = k[0]; fresh = true; }
  }
  void action(int id) override {
    static const char* K[20] = {"C", "+/-", "%", "/", "7", "8", "9", "x", "4", "5", "6", "-", "1", "2", "3", "+", "0", ".", "<", "="};
    if (id >= 0 && id < 20) key(K[id]);
  }
} calculator;

struct Torch : Screen {
  int mode = 0;
  uint32_t refreshMs() override { return mode >= 3 ? 40 : 1000; }
  bool keepAwake() override { return true; }
  void enter() override { mode = 0; sys.hal->brightness(100); }
  void leave() override { sys.hal->brightness(sys.set.brightness); }
  void draw(Canvas& c) override {
    static const char* N[5] = {"Branca", "Vermelha", "Quente", "Pisca", "SOS"};
    uint32_t ms = sys.hal->ms();
    Color col = mode == 1 ? rgb(255, 0, 0) : mode == 2 ? rgb(255, 170, 90) : WHITE;
    if (mode == 3) col = (ms / 120) % 2 ? BLACK : WHITE;
    if (mode == 4) {   // ... --- ... em unidades de 200 ms
      static const char* S = "1010100011101110111000101010000000";
      col = S[(ms / 200) % strlen(S)] == '1' ? WHITE : BLACK;
    }
    c.clear(col);
    c.round(95, H - 80, 220, 52, 26, rgb(30, 30, 36));
    c.text(W / 2, H - 54, N[mode], F18, WHITE);
    sys.hit(0, 0, W, H - 90, 1);
    sys.hit(95, H - 90, 220, 90, ID_BACK);
  }
  void action(int) override { mode = (mode + 1) % 5; }
} torch;

struct ActivityApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    char s[48];
    int y = 88 - scroll;
    float f = sys.set.goal ? sys.act.steps / (float)sys.set.goal : 0;
    c.ring(W / 2, y + 120, 112, 24, th.card);
    if (f > 0) c.arc(W / 2, y + 120, 112, 24, 0, 360 * (f > 1 ? 1 : f), th.accent);
    if (sys.imuOk) snprintf(s, sizeof(s), "%u", (unsigned)sys.act.steps); else strcpy(s, "--");
    c.text(W / 2, y + 112, s, F64, WHITE);
    c.text(W / 2, y + 160, sys.imuOk ? "passos hoje" : "sensor indispon\u00edvel", F14, th.dim);
    y += 256;
    auto stat = [&](const char* label, const char* v) {
      c.round(20, y, W - 40, 60, 22, th.card);
      c.text(42, y + 30, label, F18, th.dim, LEFT);
      c.text(W - 42, y + 30, v, F24, WHITE, RIGHT);
      y += 68;
    };
    snprintf(s, sizeof(s), "%.2f km", sys.km()); stat("Dist\u00e2ncia (estim.)", s);
    snprintf(s, sizeof(s), "%u kcal", (unsigned)sys.kcal()); stat("Calorias (estim.)", s);
    snprintf(s, sizeof(s), "%u min", (unsigned)(sys.act.activeSec / 60)); stat("Caminhando", s);
    c.text(W / 2, y + 20, "\u00daltimos 7 dias", F18, WHITE);
    uint32_t mx = sys.set.goal;
    for (int i = 0; i < 6; i++) if (sys.act.hist[i] > mx) mx = sys.act.hist[i];
    DateTime t = sys.hal->now();
    for (int i = 0; i < 7; i++) {
      uint32_t v = i == 6 ? sys.act.steps : sys.act.hist[5 - i];
      int h = mx ? (int)(130.0f * v / mx) : 0, x = 40 + i * 50;
      c.round(x, y + 46, 30, 130, 15, th.card);
      if (h > 0) c.round(x, y + 176 - (h < 30 ? 30 : h), 30, h < 30 ? 30 : h, 15, v >= sys.set.goal ? th.accent : th.accent2);
      c.text(x + 15, y + 196, WEEKDAYS_SHORT[(t.wday + 1 + i) % 7], F14, th.dim);
    }
    maxScroll = y + scroll + 230 - H;
    header(c, "Atividade");
  }
} activity;

struct Focus : Screen {   // Pomodoro 25/5
  bool running = false, rest = false;
  uint32_t end = 0, left = 25 * 60000UL;
  int done = 0;
  uint32_t refreshMs() override { return 200; }
  uint32_t total() { return (rest ? 5 : 25) * 60000UL; }
  bool keepAwake() override { return running; }
  void tick(uint32_t) override {
    if (running && (int32_t)(sys.hal->ms() - end) >= 0) {
      if (!rest) done++;
      rest = !rest;
      left = total();
      running = false;
      ringStart(rest ? "Hora da pausa" : "Voltar ao foco", "Modo Foco", false);
    }
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Foco");
    uint32_t l = running ? (end > sys.hal->ms() ? end - sys.hal->ms() : 0) : left;
    Color col = rest ? rgb(80, 220, 130) : rgb(255, 100, 80);
    c.ring(W / 2, 238, 135, 20, th.card);
    c.arc(W / 2, 238, 135, 20, 0, 360.0f * l / total(), col);
    char s[24];
    fmtDuration(s, sizeof(s), l + 999, false);
    c.text(W / 2, 228, s, F64, WHITE);
    c.text(W / 2, 282, rest ? "pausa" : "foco", F18, col);
    snprintf(s, sizeof(s), "Ciclos: %d", done);
    c.text(W / 2, 390, s, F14, th.dim);
    button(c, 30, 416, 165, 62, running ? "Pausar" : "Iniciar", 1, th.accent, BLACK, F24);
    button(c, 215, 416, 165, 62, "Reiniciar", 2, th.card, WHITE, F24);
  }
  void action(int id) override {
    if (id == 1) {
      if (running) { left = end - sys.hal->ms(); running = false; }
      else { end = sys.hal->ms() + left; running = true; }
    }
    if (id == 2) { running = false; rest = false; left = total(); }
  }
} focusApp;

struct Breathe : Screen {
  uint32_t start = 0;
  int lastPhase = -1;
  uint32_t refreshMs() override { return 33; }
  bool keepAwake() override { return sys.hal->ms() - start < 180000; }
  void enter() override { start = sys.hal->ms(); lastPhase = -1; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    uint32_t t = (sys.hal->ms() - start) % 12000;   // 4 s inspirar, 2 s segurar, 6 s soltar
    int phase = t < 4000 ? 0 : t < 6000 ? 1 : 2;
    float f = phase == 0 ? t / 4000.0f : phase == 1 ? 1 : 1 - (t - 6000) / 6000.0f;
    f = f * f * (3 - 2 * f);
    for (int i = 0; i < 6; i++) {
      float x, y;
      polar(W / 2, H / 2, i * 60 + f * 90, 20 + f * 70, x, y);
      c.circle(x, y, 44 + f * 44, i % 2 ? th.accent : th.accent2, 80);
    }
    if (phase != lastPhase) { lastPhase = phase; sys.beep(phase == 0 ? 660 : phase == 1 ? 880 : 440, 60); }
    static const char* N[3] = {"Inspire", "Segure", "Solte"};
    c.text(W / 2, 452, N[phase], F34, WHITE);
    header(c, "Respirar");
  }
} breathe;

struct Level : Screen {
  uint32_t refreshMs() override { return 40; }
  bool keepAwake() override { return true; }
  float fx = 0, fy = 0;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "N\u00edvel");
    if (!sys.imuOk) { c.text(W / 2, 250, "Sensor indispon\u00edvel", F24, th.dim); return; }
    fx += 0.2f * (sys.ax - fx);
    fy += 0.2f * (sys.ay - fy);
    float cx = W / 2, cy = 260;
    bool ok = fabsf(fx) < 0.02f && fabsf(fy) < 0.02f;
    c.ring(cx, cy, 150, 3, th.dim);
    c.ring(cx, cy, 46, 3, ok ? rgb(80, 230, 120) : th.dim);
    c.line(cx - 150, cy, cx + 150, cy, 2, rgb(50, 52, 62));
    c.line(cx, cy - 150, cx, cy + 150, 2, rgb(50, 52, 62));
    float bx = fx * 300, by = fy * 300, l = sqrtf(bx * bx + by * by);
    if (l > 116) { bx *= 116 / l; by *= 116 / l; }
    c.circle(cx - bx, cy + by, 34, ok ? rgb(80, 230, 120) : th.accent);
    char s[40];
    snprintf(s, sizeof(s), "X %+.1f\u00b0   Y %+.1f\u00b0", asinf(fx > 1 ? 1 : fx < -1 ? -1 : fx) * 57.3f, asinf(fy > 1 ? 1 : fy < -1 ? -1 : fy) * 57.3f);
    c.text(W / 2, 452, s, F24, WHITE);
  }
} level;

struct WorldClock : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    // deslocamento padrao (sem horario de verao)
    static const struct { const char* n; int off; } Z[] = {{"S\u00e3o Paulo", -3}, {"Nova York", -5}, {"Los Angeles", -8}, {"Londres", 0},
                                                         {"Lisboa", 0}, {"Paris", 1}, {"Dubai", 4}, {"T\u00f3quio", 9}, {"Sydney", 10}};
    DateTime t = sys.hal->now();
    for (int i = 0; i < 9; i++) {
      int y = 84 + i * 82 - scroll;
      c.round(16, y, W - 32, 74, 26, th.card);
      int h = t.hour - sys.set.tz + Z[i].off, d = 0;
      while (h < 0) { h += 24; d = -1; }
      while (h >= 24) { h -= 24; d = 1; }
      c.text(36, y + 28, Z[i].n, F18, WHITE, LEFT);
      c.text(36, y + 54, d < 0 ? "ontem" : d > 0 ? "amanh\u00e3" : "hoje", F14, th.dim, LEFT);
      char s[8];
      formatTime(s, sizeof(s), h, t.min);
      c.text(W - 36, y + 37, s, F34, th.accent, RIGHT);
    }
    c.text(W / 2, 84 + 9 * 82 - scroll + 10, "Hor\u00e1rio padr\u00e3o, sem ver\u00e3o", F14, th.dim);
    maxScroll = 84 + 9 * 82 + 30 - H;
    header(c, "Hora mundial");
  }
} worldClock;

struct MusicApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "M\u00fasica");
    c.roundGrad(125, 90, 160, 160, 44, th.accent, th.accent2);
    icon(c, IC_MUSIC, W / 2, 170, 80, BLACK);
    bool on = sys.hal->bleConnected();
    c.text(W / 2, 286, sys.music.track[0] ? sys.music.track : on ? "Toque algo no celular" : "Celular desconectado", F24, WHITE);
    c.text(W / 2, 322, sys.music.artist, F18, th.dim);
    button(c, 36, 362, 86, 70, "<<", 1, th.card, WHITE, F24);
    button(c, 142, 352, 126, 90, sys.music.playing ? "Pausa" : "Tocar", 2, th.accent, BLACK, F24);
    button(c, 288, 362, 86, 70, ">>", 3, th.card, WHITE, F24);
    button(c, 90, 452, 100, 44, "Vol -", 4, th.card);
    button(c, 220, 452, 100, 44, "Vol +", 5, th.card);
  }
  void action(int id) override {
    if (!sys.hal->bleConnected()) { sys.toast("Conecte o celular"); return; }
    static const char* N[5] = {"previous", "", "next", "volumedown", "volumeup"};
    const char* n = id == 2 ? (sys.music.playing ? "pause" : "play") : N[id - 1];
    if (id == 2) sys.music.playing = !sys.music.playing;
    char s[48];
    snprintf(s, sizeof(s), "{\"t\":\"music\",\"n\":\"%s\"}", n);
    sys.hal->bleSend(s);
  }
} musicApp;

struct WeatherApp : Screen {
  void enter() override {
    const Weather& w = sys.hal->weather();
    if (!w.valid && sys.hal->wifiConnected()) sys.hal->requestWeather(sys.set.city);
  }
  static const char* describe(int code) {
    return code == 0 ? "C\u00e9u limpo" : code <= 2 ? "Poucas nuvens" : code == 3 ? "Nublado" : code <= 48 ? "Neblina" : code <= 57 ? "Garoa"
           : code <= 67 ? "Chuva" : code <= 77 ? "Neve" : code <= 82 ? "Pancadas de chuva" : code <= 86 ? "Neve" : "Tempestade";
  }
  static void cityDone() { sys.saveSettings(); sys.hal->requestWeather(sys.set.city); }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    const Weather& w = sys.hal->weather();
    header(c, "Tempo");
    char s[48];
    if (w.valid) {
      c.text(W / 2, 92, w.city, F18, th.accent);
      snprintf(s, sizeof(s), "%.0f\u00b0", w.temp);
      c.text(W / 2, 168, s, F120, WHITE);
      c.text(W / 2, 250, describe(w.code), F24, th.dim);
      static const char* D[3] = {"Hoje", "Amanh\u00e3", "Depois"};
      for (int i = 0; i < 3; i++) {
        int x = 20 + i * 126;
        c.round(x, 280, 118, 124, 28, th.card);
        c.text(x + 59, 304, D[i], F14, th.dim);
        icon(c, w.dcode[i] <= 1 ? IC_SUN : IC_WEATHER, x + 59, 340, 34, rgb(255, 200, 80));
        snprintf(s, sizeof(s), "%.0f\u00b0/%.0f\u00b0", w.tmax[i], w.tmin[i]);
        c.text(x + 59, 382, s, F18, WHITE);
      }
    } else {
      icon(c, IC_WEATHER, W / 2, 190, 100, th.dim);
      c.text(W / 2, 290, w.busy ? "Buscando..." : sys.hal->wifiConnected() ? "Toque em Atualizar" : "Conecte o Wi-Fi", F24, WHITE);
      c.text(W / 2, 330, w.error, F14, rgb(255, 130, 110));
    }
    button(c, 24, 424, 176, 56, "Cidade", 1, th.card);
    button(c, 210, 424, 176, 56, "Atualizar", 2, th.accent, BLACK);
    c.text(W / 2, 494, "Dados: Open-Meteo.com", F14, th.dim);
  }
  void action(int id) override {
    if (id == 1) keyboardOpen("Cidade", sys.set.city, sizeof(sys.set.city), false, cityDone);
    if (id == 2) { if (sys.hal->wifiConnected()) sys.hal->requestWeather(sys.set.city); else sys.toast("Sem Wi-Fi"); }
  }
} weatherApp;

struct FindPhone : Screen {
  bool ringing = false;
  uint32_t refreshMs() override { return 60; }
  void leave() override { if (ringing) set(false); }
  void set(bool v) {
    ringing = v;
    sys.hal->bleSend(v ? "{\"t\":\"findPhone\",\"n\":true}" : "{\"t\":\"findPhone\",\"n\":false}");
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Achar celular");
    bool on = sys.hal->bleConnected();
    if (ringing) for (int i = 0; i < 3; i++) {
      float p = fmodf(sys.hal->ms() / 1500.0f + i / 3.0f, 1);
      c.circle(W / 2, 250, 90 + p * 110, th.accent, (int)(100 * (1 - p)));
    }
    c.circle(W / 2, 250, 95, on ? th.accent : th.card);
    icon(c, IC_PHONE, W / 2, 250, 90, on ? BLACK : th.dim);
    sys.hit(W / 2 - 110, 140, 220, 220, 1);
    c.text(W / 2, 420, !on ? "Bluetooth desligado" : ringing ? "Toque para parar" : "Toque para chamar", F24, WHITE);
    if (!on) {
      button(c, W / 2 - 100, 436, 200, 46, "Ativar Bluetooth", 2, th.accent, BLACK);
    }
  }
  void action(int id) override {
    if (id == 2) {
      sys.set.ble = true;
      sys.applyRadio();
      sys.toast("Bluetooth ativado");
      return;
    }
    if (sys.hal->bleConnected()) set(!ringing);
    else {
      sys.set.ble = true;
      sys.applyRadio();
      sys.toast("Ativando Bluetooth...");
    }
  }
} findPhone;

struct FileManagerApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Arquivos");
    icon(c, IC_FILE, W / 2, 190, 80, th.dim);
    c.text(W / 2, 290, "Cart\u00e3o SD / Armazenamento", F24, WHITE);
    c.text(W / 2, 330, "Nenhum arquivo encontrado", F14, th.dim);
  }
} fileManagerApp;

struct PasswordGeneratorApp : Screen {
  char pwd[16] = "Ab3#9Xk2!";
  void gen() {
    static const char pool[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$";
    for (int i = 0; i < 10; i++) pwd[i] = pool[sys.hal->rnd() % (sizeof(pool) - 1)];
    pwd[10] = 0;
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Senhas");
    c.round(40, 130, W - 80, 80, 20, th.card);
    c.text(W / 2, 170, pwd, F24, th.accent);
    button(c, 105, 260, 200, 56, "Gerar nova", 1, th.accent, BLACK);
  }
  void action(int id) override { if (id == 1) gen(); }
} passwordGeneratorApp;

struct UnitConverterApp : Screen {
  int cat = 0;
  double val = 10.0;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Conversor");
    static const char* cats[3] = {"Comprimento (m / cm)", "Velocidade (km/h)", "Volume (L / mL)"};
    c.text(W / 2, 90, cats[cat], F18, th.accent);
    char s[48];
    snprintf(s, sizeof(s), "Valor: %.1f", val);
    c.text(W / 2, 150, s, F34, WHITE);
    if (cat == 0) {
      snprintf(s, sizeof(s), "= %.2f cm", val * 100);
      c.text(W / 2, 220, s, F24, th.dim);
    } else if (cat == 1) {
      snprintf(s, sizeof(s), "= %.2f mph", val * 0.621);
      c.text(W / 2, 220, s, F24, th.dim);
    } else {
      snprintf(s, sizeof(s), "= %.2f mL", val * 1000);
      c.text(W / 2, 220, s, F24, th.dim);
    }
    button(c, 40, 340, 140, 56, "Categoria", 1, th.card);
    button(c, 230, 340, 140, 56, "+ 1.0", 2, th.card);
  }
  void action(int id) override {
    if (id == 1) cat = (cat + 1) % 3;
    if (id == 2) val += 1.0;
  }
} unitConverterApp;

struct GpioControllerApp : Screen {
  bool st[4] = {false, false, false, false};
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "GPIO");
    for (int i = 0; i < 4; i++) {
      int y = 90 + i * 85;
      c.round(20, y, W - 40, 72, 24, th.card);
      char s[24];
      snprintf(s, sizeof(s), "Pino GPIO %d", i + 1);
      c.text(40, y + 36, s, F18, WHITE, LEFT);
      toggle(c, W - 100, y + 18, st[i]);
      sys.hit(20, y, W - 40, 72, i);
    }
  }
  void action(int id) override {
    if (id >= 0 && id < 4) st[id] = !st[id];
  }
} gpioControllerApp;

Screen* utilApp(int ic) {
  switch (ic) {
    case IC_ALARM: return &alarmList;
    case IC_STOPWATCH: return &stopwatch;
    case IC_TIMER: return &timerApp;
    case IC_CALENDAR: return &calendarApp;
    case IC_CALC: return &calculator;
    case IC_TORCH: return &torch;
    case IC_STEPS: return &activity;
    case IC_FOCUS: return &focusApp;
    case IC_WIND: return &breathe;
    case IC_LEVEL: return &level;
    case IC_WORLD: return &worldClock;
    case IC_MUSIC: return &musicApp;
    case IC_WEATHER: return &weatherApp;
    case IC_PHONE: return &findPhone;
    case IC_FILE: return &fileManagerApp;
    case IC_VIDEO: return &fileManagerApp;
    case IC_PASSWORD: return &passwordGeneratorApp;
    case IC_SUNNY: return &unitConverterApp;
    case IC_SATELLITE: return &fileManagerApp;
    case IC_BOLT2: return &gpioControllerApp;
    case IC_MIDI: return &midiControllerApp;
    case IC_MIC: return &voiceRecorderApp;
    case IC_SCANNER: return &i2cScannerApp;
    case IC_CAMERA: return &cameraControlApp;
    case IC_DRAW: return &drawPanelApp;
    case IC_GALLERY: return &galleryApp;
    case IC_SPECTRUM: return &specAnalyzerApp;
    case IC_GAME: return &simonSaysApp;
    case IC_GPS: return &locationApp;
    case IC_USER: return &userProfileApp;
    case IC_INFO: return &fileManagerApp;
    default: return nullptr;
  }
}

// o modo Foco continua contando mesmo fora da tela
void focusBackground() { if (sys.top() != &focusApp) focusApp.tick(0); }

}  // namespace os
