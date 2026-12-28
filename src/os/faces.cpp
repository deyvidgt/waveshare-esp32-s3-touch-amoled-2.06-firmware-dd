// 12 mostradores originais. drawFace() so desenha; dados indisponiveis aparecem como "--".
#include "system.h"

namespace os {

const char* const FACE_NAMES[] = {"Digital", "Anal\u00f3gico", "An\u00e9is", "Modular", "Cron\u00f3grafo", "Neon",
                                  "Minimal", "Chuva digital", "Por extenso", "\u00d3rbitas", "Retr\u00f4 LCD", "Bin\u00e1rio",
                                  "Cyberpunk", "Sunset Glow"};
const int FACE_COUNT = sizeof(FACE_NAMES) / sizeof(FACE_NAMES[0]);

uint32_t faceRefresh(int f) {
  switch (f) {
    case 1: case 4: case 9: case 12: case 13: return 100;   // ponteiro continuo / dinamico
    case 7: return 66;
    default: return 500;
  }
}

static float smoothSec(const DateTime& t) {   // fracao de segundo para ponteiro suave
  static int last = -1;
  static uint32_t at = 0;
  if (t.sec != last) { last = t.sec; at = sys.hal->ms(); }
  float f = (sys.hal->ms() - at) / 1000.0f;
  return t.sec + (f > 0.99f ? 0.99f : f);
}

struct Data { char batt[8], steps[12], temp[10], date[24]; float goal, bf, tempFraction; Color tempColor; };

static Data collect(const DateTime& t) {
  Data d;
  int b = sys.hal->battery();
  if (b >= 0) snprintf(d.batt, sizeof(d.batt), "%d%%", b); else strcpy(d.batt, "--");
  d.bf = b < 0 ? 0 : b / 100.0f;
  if (sys.imuOk) snprintf(d.steps, sizeof(d.steps), "%u", (unsigned)sys.act.steps); else strcpy(d.steps, "--");
  d.goal = sys.set.goal ? sys.act.steps / (float)sys.set.goal : 0;
  
  const Weather& w = sys.hal->weather();
  if (w.valid) {
    snprintf(d.temp, sizeof(d.temp), "%.0f\u00b0", w.temp);
    float tempVal = w.temp;
    if (tempVal < -85.0f) tempVal = -85.0f;
    if (tempVal > 55.0f) tempVal = 55.0f;
    d.tempFraction = (tempVal - (-85.0f)) / (55.0f - (-85.0f));

    // Definição dinâmica de cor com base na temperatura:
    // - Frio extremo (-85°C): Azul Escuro (rgb(10, 30, 120))
    // - Zona amarela (27°C a 31°C): Amarelo vibrante (rgb(255, 220, 0))
    // - Calor extremo (55°C): Vermelho Escuro (rgb(140, 15, 15))
    if (tempVal <= 27.0f) {
      // De -85°C até 27°C: Azul Escuro -> Amarelo
      float ratio = (tempVal - (-85.0f)) / (27.0f - (-85.0f));
      d.tempColor = mix(rgb(10, 30, 120), rgb(255, 220, 0), (int)(ratio * 255));
    } else if (tempVal >= 31.0f) {
      // De 31°C até 55°C: Amarelo -> Vermelho Escuro
      float ratio = (tempVal - 31.0f) / (55.0f - 31.0f);
      d.tempColor = mix(rgb(255, 220, 0), rgb(140, 15, 15), (int)(ratio * 255));
    } else {
      // Entre 27°C e 31°C: Faixa totalmente amarela
      d.tempColor = rgb(255, 220, 0);
    }
  } else {
    strcpy(d.temp, "--\u00b0");
    d.tempFraction = 0.5f;
    d.tempColor = rgb(255, 200, 80);
  }

  snprintf(d.date, sizeof(d.date), "%s, %d %.3s", WEEKDAYS_SHORT[t.wday % 7], t.day, MONTHS[(t.month + 11) % 12]);
  return d;
}

static void hand(Canvas& c, float cx, float cy, float deg, float len, float w, Color col, float tail = 0) {
  float x, y, x0, y0;
  polar(cx, cy, deg, len, x, y);
  polar(cx, cy, deg + 180, tail, x0, y0);
  c.line(x0, y0, x, y, w, col);
}

static void complication(Canvas& c, int cx, int cy, const char* value, float f, int ic, Color col, int app) {
  c.arc(cx, cy, 46, 8, 225, 495, rgb(40, 42, 52));
  if (f > 0) c.arc(cx, cy, 46, 8, 225, 225 + 270 * (f > 1 ? 1 : f), col);
  icon(c, ic, cx, cy - 12, 20, col);
  c.text(cx, cy + 14, value, F18, WHITE);
  sys.hit(cx - 50, cy - 50, 100, 100, 100 + app);
}

static void faceDigital(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  char hh[4], mm[4];
  snprintf(hh, 4, "%02d", sys.set.h24 ? t.hour : (t.hour % 12 ? t.hour % 12 : 12));
  snprintf(mm, 4, "%02d", t.min);
  c.text(W / 2, 62, d.date, F24, th.accent);
  c.text(W / 2, 162, hh, F120, WHITE);
  c.text(W / 2, 268, mm, F120, th.accent);
  complication(c, 72, 400, d.batt, d.bf, IC_BOLT, rgb(70, 220, 120), IC_GEAR);
  complication(c, W / 2, 420, d.steps, d.goal, IC_STEPS, th.accent, IC_STEPS);
  complication(c, W - 72, 400, d.temp, d.tempFraction, IC_WEATHER, d.tempColor, IC_WEATHER);
}

static void faceAnalog(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  float cx = W / 2, cy = H / 2;
  for (int i = 0; i < 60; i++) {
    float x0, y0, x1, y1;
    bool h = i % 5 == 0;
    polar(cx, cy, i * 6, h ? 176 : 188, x0, y0);
    polar(cx, cy, i * 6, 198, x1, y1);
    c.line(x0, y0, x1, y1, h ? 5 : 2, h ? WHITE : th.dim);
  }
  static const char* n[4] = {"12", "3", "6", "9"};
  for (int i = 0; i < 4; i++) {
    float x, y;
    polar(cx, cy, i * 90, 146, x, y);
    c.text(x, y, n[i], F34, WHITE);
  }
  c.text(cx, cy - 70, d.date, F14, th.accent);
  c.text(cx, cy + 74, d.batt, F18, th.dim);
  float s = smoothSec(t), m = t.min + s / 60, h = (t.hour % 12) + m / 60;
  hand(c, cx, cy, h * 30, 98, 12, WHITE, 16);
  hand(c, cx, cy, m * 6, 152, 8, WHITE, 20);
  hand(c, cx, cy, s * 6, 176, 3, th.accent, 34);
  c.circle(cx, cy, 11, th.accent);
  c.circle(cx, cy, 4, BLACK);
}

static void faceRings(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  float f[3] = {d.goal, sys.act.activeSec / 1800.0f, sys.kcal() / 400.0f};
  Color col[3] = {th.accent, rgb(80, 225, 120), rgb(255, 130, 60)};
  Color bg[3] = {mix(BLACK, col[0], 55), mix(BLACK, col[1], 55), mix(BLACK, col[2], 55)};
  for (int i = 0; i < 3; i++) {
    float r = 196 - i * 27;
    c.ring(W / 2, H / 2, r, 21, bg[i]);
    float v = f[i] > 1 ? 1 : f[i];
    if (v > 0.002f) c.arc(W / 2, H / 2, r, 21, 0, v * 360, col[i]);
  }
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  c.text(W / 2, H / 2 - 12, tm, F64, WHITE);
  c.text(W / 2, H / 2 - 66, d.date, F14, th.dim);
  c.text(W / 2, H / 2 + 46, d.steps, F24, th.accent);
  c.text(W / 2, H / 2 + 74, "passos", F14, th.dim);
  sys.hit(100, 150, 210, 200, 100 + IC_STEPS);
}

static void faceModular(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  char tm[8], sec[4];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  snprintf(sec, sizeof(sec), "%02d", t.sec);
  c.roundGrad(18, 20, W - 36, 170, 44, th.accent, th.accent2);
  c.text(W / 2, 54, d.date, F18, BLACK);
  c.text(W / 2, 114, tm, F64, BLACK);
  c.text(W / 2, 166, sec, F18, BLACK);
  auto tile = [&](int x, int y, int ic, const char* v, const char* l, int app) {
    c.round(x, y, 181, 132, 34, th.card);
    icon(c, ic, x + 36, y + 34, 28, th.accent);
    c.text(x + 24, y + 80, v, F34, WHITE, LEFT);
    c.text(x + 24, y + 112, l, F14, th.dim, LEFT);
    sys.hit(x, y, 181, 132, 100 + app);
  };
  tile(18, 202, IC_STEPS, d.steps, "passos", IC_STEPS);
  tile(211, 202, IC_WEATHER, d.temp, "tempo", IC_WEATHER);
  tile(18, 346, IC_BOLT, d.batt, "bateria", IC_GEAR);
  char al[8] = "--:--";
  for (int i = 0; i < MAX_ALARMS; i++)
    if (sys.alarms[i].on) { formatTime(al, sizeof(al), sys.alarms[i].hour, sys.alarms[i].min); break; }
  tile(211, 346, IC_ALARM, al, "alarme", IC_ALARM);
}

static void faceChrono(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  float cx = W / 2, cy = H / 2, s = smoothSec(t), m = t.min + s / 60, h = (t.hour % 12) + m / 60;
  c.ring(cx, cy, 203, 3, th.dim);
  for (int i = 0; i < 12; i++) {
    float x0, y0, x1, y1;
    polar(cx, cy, i * 30, 172, x0, y0);
    polar(cx, cy, i * 30, 194, x1, y1);
    c.line(x0, y0, x1, y1, 7, i % 3 ? WHITE : th.accent);
  }
  auto dial = [&](float x, float y, float frac, const char* label, const char* val) {
    c.ring(x, y, 48, 2, th.dim);
    for (int i = 0; i < 10; i++) { float a, b, e, f; polar(x, y, i * 36, 40, a, b); polar(x, y, i * 36, 46, e, f); c.line(a, b, e, f, 2, th.dim); }
    c.text(x, y + 20, val, F14, WHITE);
    c.text(x, y - 18, label, F14, th.dim);
    hand(c, x, y, frac * 360, 40, 3, th.accent2);
    c.circle(x, y, 5, WHITE);
  };
  dial(cx, cy - 88, d.bf, "BAT", d.batt);
  dial(cx - 90, cy + 20, d.goal > 1 ? 1 : d.goal, "PASSOS", d.steps);
  char day[4];
  snprintf(day, 4, "%d", t.day);
  dial(cx + 90, cy + 20, t.day / 31.0f, WEEKDAYS_SHORT[t.wday % 7], day);
  hand(c, cx, cy, h * 30, 106, 11, WHITE, 16);
  hand(c, cx, cy, m * 6, 160, 7, WHITE, 20);
  hand(c, cx, cy, s * 6, 190, 3, rgb(255, 80, 60), 40);
  c.circle(cx, cy, 10, rgb(255, 80, 60));
}

static void faceNeon(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  for (int i = 0; i < 4; i++) {   // brilho em camadas
    Color g = mix(BLACK, i < 2 ? th.accent : th.accent2, 40 + i * 70);
    c.frame(18 + i * 3, 18 + i * 3, W - 36 - i * 6, H - 36 - i * 6, 66 - i * 3, 3, g);
  }
  static const int off[8][2] = {{-4, 0}, {4, 0}, {0, -4}, {0, 4}, {-3, -3}, {3, 3}, {-3, 3}, {3, -3}};
  for (auto& o : off) c.text(W / 2 + o[0], 220 + o[1], tm, F120, th.accent, CENTER, 55);
  c.text(W / 2, 220, tm, F120, WHITE);
  c.text(W / 2, 96, d.date, F24, th.accent2);
  for (int i = 0; i < 60; i++) c.rect(58 + i * 5, 322, 3, i == t.sec ? 24 : 12, i <= t.sec ? th.accent : rgb(40, 42, 52));
  char l[48];
  snprintf(l, sizeof(l), "%s   \u2022   %s passos", d.batt, d.steps);
  c.text(W / 2, 400, l, F18, th.dim);
}

static void faceMinimal(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  c.text(W / 2, H / 2 - 10, tm, F120, WHITE);
  c.text(W / 2, H / 2 + 86, d.date, F18, th.dim);
  c.round(W / 2 - 60, H / 2 + 120, 120, 4, 2, rgb(35, 36, 44));
  c.round(W / 2 - 60, H / 2 + 120, 2 + 118 * t.sec / 59, 4, 2, th.accent);
}

static void faceRain(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  uint32_t ms = sys.hal->ms();
  static const char* G = "0123456789ABCDEFHKMNXZ<>+=*";
  for (int col = 0; col < 17; col++) {
    uint32_t seed = col * 2654435761u;
    int speed = 60 + (seed >> 5) % 110, len = 6 + (seed >> 11) % 9;
    int head = (int)((ms / speed + (seed >> 17)) % (H / 24 + len));
    for (int k = 0; k < len; k++) {
      int row = head - k;
      if (row < 0 || row > H / 24) continue;
      char s[2] = {G[(seed + row * 31 + ms / 400 * (k < 2)) % strlen(G)], 0};
      Color cl = k == 0 ? WHITE : mix(BLACK, th.accent, 190 - k * 180 / len);
      c.text(14 + col * 24, row * 24 + 12, s, F18, cl);
    }
  }
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  c.round(46, 176, W - 92, 150, 40, BLACK, 215);
  c.text(W / 2, 234, tm, F64, WHITE);
  c.text(W / 2, 296, d.date, F18, th.accent);
}

static void numberWords(int n, char* out, size_t sz) {
  static const char* U[] = {"zero", "uma", "duas", "tr\u00eas", "quatro", "cinco", "seis", "sete", "oito", "nove", "dez", "onze", "doze",
                            "treze", "quatorze", "quinze", "dezesseis", "dezessete", "dezoito", "dezenove"};
  static const char* D[] = {"", "", "vinte", "trinta", "quarenta", "cinquenta"};
  if (n < 20) snprintf(out, sz, "%s", U[n]);
  else if (n % 10 == 0) snprintf(out, sz, "%s", D[n / 10]);
  else snprintf(out, sz, "%s e %s", D[n / 10], n % 10 == 1 ? "um" : n % 10 == 2 ? "dois" : U[n % 10]);
}

static void faceWords(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  char h[40], m[48];
  int hr = t.hour;
  const char* verb = "S\u00e3o";
  if (hr == 0) { strcpy(h, "meia-noite"); verb = "\u00c9"; }
  else if (hr == 12) { strcpy(h, "meio-dia"); verb = "\u00c9"; }
  else { numberWords(hr > 12 ? hr - 12 : hr, h, sizeof(h)); if (hr % 12 == 1) verb = "\u00c9"; }
  if (t.min == 0) strcpy(m, (hr % 12) == 0 ? "em ponto" : (hr % 12) == 1 ? "hora em ponto" : "horas em ponto");
  else if (t.min == 30) strcpy(m, "e meia");
  else {
    char w[40];
    if (t.min == 1) strcpy(w, "um"); else if (t.min == 2) strcpy(w, "dois"); else numberWords(t.min, w, sizeof(w));
    snprintf(m, sizeof(m), "e %s", w);
  }
  c.text(40, 86, verb, F52, th.dim, LEFT);
  const Font& hf = c.textW(h, F52) > W - 60 ? F34 : F52;
  c.text(40, 162, h, hf, th.accent, LEFT);
  c.wrap(40, 240, W - 70, m, F52, WHITE, 3);
  c.text(40, H - 62, d.date, F18, th.dim, LEFT);
}

static void faceOrbit(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  float cx = W / 2, cy = H / 2, s = smoothSec(t), m = t.min + s / 60, h = (t.hour % 12) + m / 60;
  uint32_t r = 12345;
  for (int i = 0; i < 90; i++) {
    r = r * 1103515245u + 12345;
    int x = (r >> 8) % W;
    r = r * 1103515245u + 12345;
    int y = (r >> 8) % H;
    c.circle(x, y, 1 + (i % 9 == 0), th.dim, 140);
  }
  c.circle(cx, cy, 52, mix(BLACK, th.accent, 60));
  c.circle(cx, cy, 40, th.accent);
  c.circle(cx - 10, cy - 10, 16, WHITE, 70);
  float rr[3] = {90, 138, 184}, ang[3] = {h * 30, m * 6, s * 6}, sz[3] = {18, 13, 7};
  Color col[3] = {th.accent2, WHITE, rgb(255, 180, 70)};
  for (int i = 0; i < 3; i++) {
    c.ring(cx, cy, rr[i], 2, rgb(42, 44, 58));
    float x, y;
    polar(cx, cy, ang[i], rr[i] - 1, x, y);
    c.circle(x, y, sz[i] + 5, col[i], 60);
    c.circle(x, y, sz[i], col[i]);
  }
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  c.text(cx, 26, tm, F24, WHITE);
  c.text(cx, H - 26, d.date, F14, th.dim);
}

static void seg(Canvas& c, int x, int y, int w, int h, int t, int digit, Color on, Color off) {
  static const uint8_t M[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
  uint8_t m = M[digit % 10];
  int hh = h / 2;
  int R[7][4] = {{x + t / 2, y, w - t, t}, {x + w - t, y + t / 2, t, hh - t / 2 - 2}, {x + w - t, y + hh + 2, t, hh - t / 2 - 2},
                 {x + t / 2, y + h - t, w - t, t}, {x, y + hh + 2, t, hh - t / 2 - 2}, {x, y + t / 2, t, hh - t / 2 - 2}, {x + t / 2, y + hh - t / 2, w - t, t}};
  for (int i = 0; i < 7; i++) c.round(R[i][0] + 1, R[i][1] + 1, R[i][2] - 2, R[i][3] - 2, t / 2, (m >> i) & 1 ? on : off);
}

static void faceLcd(Canvas& c, const DateTime& t, const Data& d) {
  Color bg = rgb(150, 172, 140), on = rgb(20, 30, 22), off = rgb(138, 160, 130);
  c.round(14, 110, W - 28, 270, 30, bg);
  c.frame(14, 110, W - 28, 270, 30, 5, rgb(80, 90, 80));
  c.text(W / 2, 66, "CRON\u00d3METRO DIGITAL", F14, sys.theme().dim);
  c.text(44, 146, WEEKDAYS_SHORT[t.wday % 7], F24, on, LEFT);
  char dm[8];
  snprintf(dm, sizeof(dm), "%02d/%02d", t.day, t.month);
  c.text(W - 44, 146, dm, F24, on, RIGHT);
  int hr = sys.set.h24 ? t.hour : (t.hour % 12 ? t.hour % 12 : 12);
  int dg[4] = {hr / 10, hr % 10, t.min / 10, t.min % 10};
  int xs[4] = {36, 114, 222, 300};
  for (int i = 0; i < 4; i++) seg(c, xs[i], 178, 72, 138, 14, dg[i], on, off);
  if (t.sec % 2 == 0) { c.round(198, 216, 14, 14, 3, on); c.round(198, 266, 14, 14, 3, on); }
  seg(c, 300, 326, 30, 42, 6, t.sec / 10, on, off);
  seg(c, 338, 326, 30, 42, 6, t.sec % 10, on, off);
  c.text(44, 350, d.batt, F18, on, LEFT);
  char s[32];
  snprintf(s, sizeof(s), "%s passos", d.steps);
  c.text(W / 2, 430, s, F18, sys.theme().dim);
}

static void faceBinary(Canvas& c, const DateTime& t, const Data& d) {
  const Theme& th = sys.theme();
  int v[6] = {t.hour / 10, t.hour % 10, t.min / 10, t.min % 10, t.sec / 10, t.sec % 10};
  int xs[6] = {50, 108, 176, 234, 302, 360};
  for (int i = 0; i < 6; i++) {
    for (int b = 0; b < 4; b++) {
      bool on = v[i] & (1 << b);
      c.circle(xs[i], 340 - b * 62, 23, on ? (i < 2 ? th.accent : i < 4 ? th.accent2 : WHITE) : rgb(30, 32, 42));
    }
    char s[2] = {(char)('0' + v[i]), 0};
    c.text(xs[i], 396, s, F24, th.dim);
  }
  c.text(W / 2, 70, d.date, F24, WHITE);
  c.text(W / 2, 452, "8  4  2  1", F14, th.dim);
}

static void faceCyberpunk(Canvas& c, const DateTime& t, const Data& d) {
  c.clear(rgb(10, 8, 18));
  // HUD Cyberpunk estilo sci-fi
  c.round(20, 40, W - 40, H - 80, 24, rgb(25, 18, 40));
  c.frame(20, 40, W - 40, H - 80, 24, 2, rgb(255, 0, 127));
  
  c.text(W / 2, 74, "SYS.ONLINE // 0x492F", F14, rgb(0, 255, 255));
  
  char hh[8], mm[8];
  snprintf(hh, sizeof(hh), "%02d", sys.set.h24 ? t.hour : (t.hour % 12 ? t.hour % 12 : 12));
  snprintf(mm, sizeof(mm), "%02d", t.min);
  
  c.text(W / 2, 170, hh, F120, rgb(255, 0, 127));
  c.text(W / 2, 280, mm, F120, rgb(0, 255, 255));
  
  c.text(W / 2, 360, d.date, F18, WHITE);
  
  char info[48];
  snprintf(info, sizeof(info), "BATT: %s  STEPS: %s", d.batt, d.steps);
  c.text(W / 2, 410, info, F14, rgb(0, 255, 128));
}

static void faceSunsetGlow(Canvas& c, const DateTime& t, const Data& d) {
  c.roundGrad(0, 0, W, H, 0, rgb(255, 90, 40), rgb(110, 20, 80));
  char tm[8];
  formatTime(tm, sizeof(tm), t.hour, t.min);
  c.text(W / 2, 180, tm, F120, WHITE);
  c.text(W / 2, 270, d.date, F24, rgb(255, 220, 150));
  
  c.round(40, 340, W - 80, 70, 35, rgb(0, 0, 0), 100);
  char inf[48];
  snprintf(inf, sizeof(inf), "%s  |  %s  |  %s", d.batt, d.steps, d.temp);
  c.text(W / 2, 375, inf, F18, WHITE);
}

void drawFace(Canvas& c, int face) {
  DateTime t = sys.hal->now();
  Data d = collect(t);
  typedef void (*Fn)(Canvas&, const DateTime&, const Data&);
  static const Fn F[] = {faceDigital, faceAnalog, faceRings, faceModular, faceChrono, faceNeon,
                         faceMinimal, faceRain, faceWords, faceOrbit, faceLcd, faceBinary,
                         faceCyberpunk, faceSunsetGlow};
  F[face % FACE_COUNT](c, t, d);
  if (!sys.hal->timeValid()) c.text(W / 2, 16, "Ajuste o rel\u00f3gio", F14, rgb(255, 180, 70));
}

}  // namespace os
