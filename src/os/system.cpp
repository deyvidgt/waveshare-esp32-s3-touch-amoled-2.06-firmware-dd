#include "system.h"
#include <stdlib.h>

namespace os {

System sys;
void focusBackground();

const Theme THEMES[] = {
    {"Meia-noite", rgb(64, 156, 255), rgb(130, 100, 255), rgb(24, 28, 40), rgb(125, 135, 160)},
    {"Aurora", rgb(48, 230, 170), rgb(70, 190, 255), rgb(18, 34, 34), rgb(120, 155, 150)},
    {"P\u00f4r do sol", rgb(255, 122, 60), rgb(255, 60, 130), rgb(40, 25, 26), rgb(170, 135, 130)},
    {"Orqu\u00eddea", rgb(230, 90, 220), rgb(140, 100, 255), rgb(36, 22, 40), rgb(160, 130, 165)},
    {"Ouro", rgb(232, 192, 100), rgb(255, 232, 170), rgb(34, 30, 22), rgb(160, 148, 120)},
    {"Carmim", rgb(255, 72, 80), rgb(255, 150, 80), rgb(40, 22, 25), rgb(165, 128, 132)},
    {"Lim\u00e3o", rgb(180, 240, 50), rgb(40, 220, 130), rgb(28, 34, 20), rgb(140, 155, 120)},
    {"Grafite", rgb(225, 228, 235), rgb(150, 156, 170), rgb(30, 31, 34), rgb(130, 133, 140)},
    {"Cyberpunk", rgb(255, 0, 127), rgb(0, 255, 255), rgb(15, 10, 25), rgb(180, 120, 200)},
    {"Esmeralda", rgb(0, 230, 118), rgb(29, 233, 182), rgb(10, 30, 20), rgb(130, 190, 150)},
    {"Sunset Glow", rgb(255, 145, 0), rgb(224, 64, 251), rgb(26, 15, 30), rgb(190, 140, 170)},
    {"Minimal White", rgb(40, 40, 40), rgb(100, 100, 100), rgb(245, 245, 248), rgb(100, 100, 110)},
    {"Neon Matrix", rgb(0, 255, 65), rgb(0, 200, 255), rgb(10, 22, 14), rgb(120, 180, 130)},
    {"Deep Space", rgb(180, 130, 255), rgb(255, 100, 200), rgb(15, 12, 28), rgb(140, 130, 170)},
    {"Solar Gold", rgb(255, 204, 0), rgb(255, 102, 0), rgb(32, 24, 16), rgb(180, 160, 130)},
    {"Oceanic", rgb(0, 180, 255), rgb(0, 255, 180), rgb(12, 24, 32), rgb(120, 160, 180)},
};
const int THEME_COUNT = sizeof(THEMES) / sizeof(THEMES[0]);

const char* const WEEKDAYS[7] = {"Domingo", "Segunda-feira", "Ter\u00e7a-feira", "Quarta-feira", "Quinta-feira", "Sexta-feira", "S\u00e1bado"};
const char* const WEEKDAYS_SHORT[7] = {"DOM", "SEG", "TER", "QUA", "QUI", "SEX", "S\u00c1B"};
const char* const MONTHS[12] = {"janeiro", "fevereiro", "mar\u00e7o", "abril", "maio", "junho", "julho", "agosto", "setembro", "outubro", "novembro", "dezembro"};

int daysInMonth(int y, int m) {
  static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) return 29;
  return d[(m - 1) % 12];
}
int weekdayOf(int y, int m, int d) {  // Sakamoto
  static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  if (m < 3) y--;
  return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}

void formatTime(char* out, size_t n, int h, int m) {
  if (!sys.set.h24) { h %= 12; if (!h) h = 12; }
  snprintf(out, n, "%02d:%02d", h, m);
}
void fmtDuration(char* out, size_t n, uint32_t ms, bool tenths) {
  unsigned s = ms / 1000, h = s / 3600, m = (s / 60) % 60;
  s %= 60;
  if (h) snprintf(out, n, "%u:%02u:%02u", h, m, s);
  else if (tenths) snprintf(out, n, "%02u:%02u.%u", m, s, (unsigned)((ms % 1000) / 100));
  else snprintf(out, n, "%02u:%02u", m, s);
}

int StepDetector::feed(float x, float y, float z, uint32_t ms) {
  float mag = sqrtf(x * x + y * y + z * z);
  lp += 0.35f * (mag - lp);
  base += 0.03f * (mag - base);
  float s = lp - base;
  if (s < -0.04f) armed = true;
  if (!armed || s < 0.09f || s > 1.2f) return 0;
  uint32_t dt = ms - last;
  if (dt < 280) return 0;
  armed = false;
  last = ms;
  if (dt > 1600) { streak = 1; return 0; }
  streak++;
  if (streak < 6) return 0;
  if (streak == 6) return 6;   // credita a sequencia que confirmou a caminhada
  streak = 7;
  return 1;
}

// ---------------------------------------------------------------- inicializacao
void System::begin(Hal* h) {
  hal = h;
  fb = (uint16_t*)hal->alloc(W * H * 2);
  bufA = (uint16_t*)hal->alloc(W * H * 2);
  bufB = (uint16_t*)hal->alloc(W * H * 2);
  cv.fb = fb;
  cv.clear();

  Settings s;
  if (hal->load("settings", &s, sizeof(s)) && s.ver == set.ver) set = s;
  if (!hal->load("alarms", alarms, sizeof(alarms))) {
    memset(alarms, 0, sizeof(alarms));
    alarms[0] = {7, 0, 0x3E, false};
  }
  hal->load("activity", &act, sizeof(act));
  hal->load("scores", &scores, sizeof(scores));
  hal->volume(set.volume);
  hal->brightness(set.brightness);
  applyRadio();

  depth = 1;
  stack[0] = &faceScreen;
  push(&bootAnimScreen, NONE);
  lastActivity = lastLoop = hal->ms();
  if (!set.name[0]) push(&bootAnimScreen, NONE);
  everySecond();
}

void System::applyRadio() {
  hal->wifi(set.wifi, set.ssid, set.pass);
  hal->ble(set.ble);
}

// ---------------------------------------------------------------- navegacao
void System::push(Screen* s, Anim a) {
  if (!s || (depth && stack[depth - 1] == s)) return;
  if (depth == MAX_DEPTH) depth--;
  if (a != NONE) memcpy(bufA, fb, W * H * 2);
  if (depth) stack[depth - 1]->leave();
  stack[depth++] = s;
  s->scroll = 0;
  s->enter();
  transition(a);
}
void System::replace(Screen* s, Anim a) {
  if (a != NONE) memcpy(bufA, fb, W * H * 2);
  stack[depth - 1]->leave();
  stack[depth - 1] = s;
  s->scroll = 0;
  s->enter();
  transition(a);
}
void System::pop(Anim a) {
  if (depth <= 1) return;
  if (a != NONE) memcpy(bufA, fb, W * H * 2);
  stack[--depth]->leave();
  transition(a);
}
void System::home(Anim a) {
  if (depth <= 1) return;
  if (a != NONE) memcpy(bufA, fb, W * H * 2);
  while (depth > 1) stack[--depth]->leave();
  transition(a);
}
void System::transition(Anim a) {
  dirty = true;
  swallow = down;
  if (a == NONE || !awake) { anim = NONE; return; }
  Canvas c;
  c.fb = bufB;
  paint(c);
  anim = a;
  animStart = hal->ms();
}

void System::hit(int x, int y, int w, int h, int id) {
  if (hitCount < MAX_HITS) hits[hitCount++] = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id};
}
int System::hitAt(int x, int y) {
  for (int i = hitCount - 1; i >= 0; i--)
    if (x >= hits[i].x && x < hits[i].x + hits[i].w && y >= hits[i].y && y < hits[i].y + hits[i].h) return hits[i].id;
  return ID_NONE;
}

void System::toast(const char* t) {
  snprintf(toastText, sizeof(toastText), "%s", t);
  toastUntil = hal->ms() + 1800;
  dirty = true;
}

void System::wake() {
  lastActivity = hal->ms();
  if (top() == &aodScreen) pop(NONE);
  if (!awake) { awake = true; dirty = true; render(hal->ms()); }
  hal->brightness(set.brightness);
}
void System::sleep() {
  home();
  if (set.aod) { push(&aodScreen, NONE); hal->brightness(8); return; }
  awake = false;
  hal->brightness(0);
}

// ---------------------------------------------------------------- notificacoes / celular
void System::addNote(const char* app, const char* title, const char* body) {
  if (noteCount == MAX_NOTES) noteCount--;
  memmove(notes + 1, notes, sizeof(Note) * noteCount);
  noteCount++;
  Note& n = notes[0];
  snprintf(n.app, sizeof(n.app), "%s", app);
  snprintf(n.title, sizeof(n.title), "%s", title);
  snprintf(n.body, sizeof(n.body), "%s", body);
  DateTime t = hal->now();
  n.hour = t.hour;
  n.min = t.min;
  if (set.dnd) return;
  wake();
  bannerUntil = hal->ms() + 4000;
  hal->tone(2200, 60);
  hal->vibrate(250);
}

// extrai o valor de "chave":"texto" (ou numero) de uma linha JSON simples
static bool jsonGet(const char* s, const char* key, char* out, size_t n) {
  char pat[24];
  snprintf(pat, sizeof(pat), "\"%s\":", key);
  const char* p = strstr(s, pat);
  if (!p) { snprintf(pat, sizeof(pat), "%s:", key); p = strstr(s, pat); }
  if (!p) return false;
  p += strlen(pat);
  while (*p == ' ') p++;
  size_t i = 0;
  if (!strncmp(p, "atob(\"", 6)) {   // texto em base64 (bytes Latin-1)
    uint32_t bits = 0;
    int have = 0;
    for (p += 6; *p && *p != '"' && *p != '=' && i + 3 < n; p++) {
      int v = *p >= 'A' && *p <= 'Z' ? *p - 'A' : *p >= 'a' && *p <= 'z' ? *p - 'a' + 26 : *p >= '0' && *p <= '9' ? *p - '0' + 52 : *p == '+' ? 62 : *p == '/' ? 63 : -1;
      if (v < 0) continue;
      bits = (bits << 6) | v;
      have += 6;
      if (have < 8) continue;
      have -= 8;
      unsigned cp = (bits >> have) & 255;
      if (cp < 0x80) out[i++] = cp < 32 ? ' ' : cp;
      else { out[i++] = 0xC0 | (cp >> 6); out[i++] = 0x80 | (cp & 63); }
    }
  } else if (*p == '"') {
    for (p++; *p && *p != '"' && i + 4 < n; p++) {
      if (*p != '\\' || !p[1]) { out[i++] = *p; continue; }
      p++;
      unsigned cp = 0;
      if (*p == 'u' && sscanf(p + 1, "%4x", &cp) == 1 && strlen(p) >= 5) p += 4;
      else if (*p == 'x' && sscanf(p + 1, "%2x", &cp) == 1 && strlen(p) >= 3) p += 2;
      else cp = (*p == 'n' || *p == 't') ? ' ' : (unsigned char)*p;
      if (cp < 0x80) out[i++] = cp;
      else if (cp < 0x800) { out[i++] = 0xC0 | (cp >> 6); out[i++] = 0x80 | (cp & 63); }
      else out[i++] = '?';
    }
  } else {
    while (*p && *p != ',' && *p != '}' && i + 1 < n) out[i++] = *p++;
  }
  out[i] = 0;
  return true;
}

void System::onPhoneLine(const char* line) {
  const char* p = strstr(line, "setTime(");
  if (p) {
    long long epoch = strtoll(p + 8, nullptr, 10);
    const char* z = strstr(line, "setTimeZone(");
    if (z) { set.tz = (int8_t)atoi(z + 12); saveSettings(); }
    if (epoch > 1700000000LL) {
      long long local = epoch + set.tz * 3600;
      long days = local / 86400, rem = local % 86400;
      // dias desde 1970 -> data civil
      long zz = days + 719468, era = zz / 146097, doe = zz - era * 146097;
      long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365, doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
      long mp = (5 * doy + 2) / 153;
      DateTime t;
      t.day = doy - (153 * mp + 2) / 5 + 1;
      t.month = mp < 10 ? mp + 3 : mp - 9;
      t.year = yoe + era * 400 + (t.month <= 2);
      t.hour = rem / 3600;
      t.min = (rem / 60) % 60;
      t.sec = rem % 60;
      t.wday = weekdayOf(t.year, t.month, t.day);
      hal->setTime(t);
      dirty = true;
    }
  }
  const char* g = strstr(line, "GB(");
  if (!g) return;
  char type[20] = "", a[48] = "", b[64] = "", body[128] = "";
  if (!jsonGet(g, "t", type, sizeof(type))) return;
  if (!strcmp(type, "notify")) {
    jsonGet(g, "src", a, sizeof(a));
    if (!jsonGet(g, "title", b, sizeof(b))) jsonGet(g, "sender", b, sizeof(b));
    jsonGet(g, "body", body, sizeof(body));
    if (b[0] || body[0]) addNote(a, b, body);
  } else if (!strcmp(type, "call")) {
    char cmd[16] = "";
    jsonGet(g, "cmd", cmd, sizeof(cmd));
    jsonGet(g, "name", b, sizeof(b));
    jsonGet(g, "number", body, sizeof(body));
    if (!strcmp(cmd, "incoming")) addNote("Telefone", b[0] ? b : "Chamada", body);
  } else if (!strcmp(type, "musicinfo")) {
    jsonGet(g, "artist", music.artist, sizeof(music.artist));
    jsonGet(g, "track", music.track, sizeof(music.track));
  } else if (!strcmp(type, "musicstate")) {
    jsonGet(g, "state", a, sizeof(a));
    music.playing = !strcmp(a, "play");
  } else if (!strcmp(type, "find")) {
    jsonGet(g, "n", a, sizeof(a));
    if (!strcmp(a, "true")) ringStart("Estou aqui!", "Procurado pelo celular", false);
  }
  dirty = true;
}

// ---------------------------------------------------------------- laco principal
// Dorme entre as amostras quando nada precisa rodar. Tela apagada: 20 ms (IMU e relogio).
// Tela acesa parada: 50 ms (toque acorda). Qualquer app com animacao, cronometro, timer,
// alarme (tela de toque com keepAwake), MP3, toast, Wi-Fi ou BLE mantem o aparelho acordado.
bool System::idle() {
  uint32_t now = hal->ms();
  if (awake) {   // com a tela acesa, qualquer redesenho pendente ou animacao impede o sono
    if (dirty || anim != NONE || now < toastUntil || now < bannerUntil) return false;
    if (top()->keepAwake() || top()->refreshMs() < 200) return false;
  }
  if (hal->mediaActive() || tmRun || swRun || set.ble || set.wifi) return false;
  return hal->idleSleep(awake ? 50 : 20);
}

void System::loop() {
  uint32_t now = hal->ms();
  uint32_t dt = now - lastLoop;
  lastLoop = now;

  handleButton(now);
  handleTouch(now);
  if (now - lastImu >= 20) { lastImu = now; sensors(now); }
  if (now - lastSecond >= 1000) { lastSecond = now; everySecond(); }
  static char line[1024];
  while (set.ble && hal->bleRead(line, sizeof(line))) onPhoneLine(line);
  if (tmRun && (int32_t)(now - tmEnd) >= 0) {
    tmRun = false;
    tmLeft = 0;
    ringStart("Tempo esgotado", "Temporizador", false);
  }
  if (awake) {
    top()->tick(dt);
    if (top()->keepAwake()) lastActivity = now;
    if (top() != &aodScreen && now - lastActivity > (uint32_t)set.timeoutS * 1000) sleep();
  }
  render(now);
}

void System::handleButton(uint32_t now) {
  bool b = hal->button();
  if (b && !btnWas) btnAt = now;
  if (!b && btnWas) {
    if (!awake || top() == &aodScreen) wake();
    else if (now - btnAt > 700) push(&controlScreen, FROM_TOP);
    else if (depth > 1) { lastActivity = now; home(FROM_LEFT); }
    else sleep();
  }
  btnWas = b;
}

void System::handleTouch(uint32_t now) {
  int x = lx, y = ly;
  bool t = hal->touch(x, y);
  if (!awake || top() == &aodScreen) {
    if (t && !down) { wake(); swallow = true; }
    down = t;
    return;
  }
  if (anim != NONE) { down = t; swallow = t; return; }
  if (swallow) { if (!t) { swallow = false; down = false; } return; }

  if (t) lastActivity = now;
  if (t && !down) {                       // pressionou
    sx = lx = x;
    sy = ly = y;
    downAt = now;
    moved = longFired = false;
    vel = 0;
    scroll0 = top()->scroll;
    grabbed = top()->grab(x, y);
    if (grabbed) { top()->touch(x, y, true); dirty = true; }
  } else if (t) {                         // arrastando
    int dy = y - ly;
    vel = vel * 0.5f + dy * 0.5f;
    lx = x;
    ly = y;
    if (abs(x - sx) > 14 || abs(y - sy) > 14) moved = true;
    if (grabbed) { top()->touch(x, y, true); dirty = true; }
    else if (moved && top()->maxScroll > 0 && abs(y - sy) > abs(x - sx)) {
      int s = scroll0 - (y - sy);
      top()->scroll = s < 0 ? 0 : s > top()->maxScroll ? top()->maxScroll : s;
      dirty = true;
    } else if (!moved && !longFired && now - downAt > 600) {
      longFired = true;
      int id = hitAt(sx, sy);
      top()->longPress(id);
      dirty = true;
    }
  } else if (down) {                      // soltou
    if (grabbed) { top()->touch(lx, ly, false); dirty = true; }
    else if (!longFired) {
      int dx = lx - sx, dy = ly - sy;
      if (!moved) {
        int id = hitAt(sx, sy);
        if (id == ID_BACK) { beep(); pop(); }
        else if (id != ID_NONE) { beep(); top()->action(id); }
        dirty = true;
      } else if (abs(dx) > 60 && abs(dx) > abs(dy)) {
        Dir d = dx > 0 ? SW_RIGHT : SW_LEFT;
        if (!top()->swipe(d) && d == SW_RIGHT) pop();
      } else if (abs(dy) > 60) {
        Dir d = dy > 0 ? SW_DOWN : SW_UP;
        bool scrolled = top()->maxScroll > 0 && top()->scroll != scroll0;
        if (!scrolled) top()->swipe(d);
      }
    }
  }
  if (!t && !down && fabsf(vel) > 1.5f && top()->maxScroll > 0) {   // inercia
    int s = top()->scroll - (int)vel;
    vel *= 0.90f;
    top()->scroll = s < 0 ? 0 : s > top()->maxScroll ? top()->maxScroll : s;
    dirty = true;
  }
  down = t;
}

void System::sensors(uint32_t now) {
  float x, y, z;
  imuOk = hal->imu(x, y, z);
  if (!imuOk) return;
  ax = x; ay = y; az = z;
  act.steps += steps.feed(x, y, z, now);
  if (set.raise && (!awake || top() == &aodScreen)) {   // levantar o pulso
    if (fabsf(z) < 0.45f) lowAzAt = now;
    if (fabsf(z) > 0.8f && fabsf(prevAz) <= 0.8f && lowAzAt && now - lowAzAt < 700) { lowAzAt = 0; wake(); }
  }
  prevAz = z;
}

void System::everySecond() {
  focusBackground();
  DateTime t = hal->now();
  if (!hal->timeValid()) return;
  uint32_t key = t.year * 10000 + t.month * 100 + t.day;
  if (act.dayKey != key) {
    if (act.dayKey) {
      memmove(act.hist + 1, act.hist, sizeof(uint32_t) * 6);
      act.hist[0] = act.steps;
    }
    act.dayKey = key;
    act.steps = act.activeSec = 0;
    saveActivity();
  }
  if (steps.streak >= 6 && hal->ms() - steps.last < 2000) act.activeSec++;
  static uint32_t savedSteps = 0;
  if (t.sec == 0 && act.steps != savedSteps) { savedSteps = act.steps; saveActivity(); }

  int minute = t.hour * 60 + t.min;
  if (minute != lastAlarmMinute) {
    lastAlarmMinute = minute;
    for (int i = 0; i < MAX_ALARMS; i++) {
      Alarm& a = alarms[i];
      if (!a.on || a.hour != t.hour || a.min != t.min) continue;
      if (a.days && !(a.days & (1 << t.wday))) continue;
      if (!a.days) { a.on = false; saveAlarms(); }
      char sub[24];
      formatTime(sub, sizeof(sub), a.hour, a.min);
      ringStart("Alarme", sub, true);
    }
  }
}

// ---------------------------------------------------------------- desenho
void System::paint(Canvas& c) {
  c.noClip();
  c.clear();
  hitCount = 0;
  top()->maxScroll = 0;
  top()->draw(c);
  c.noClip();
  uint32_t now = hal->ms();
  if (now < bannerUntil && noteCount) {
    c.round(14, 12, W - 28, 104, 30, theme().card);
    c.frame(14, 12, W - 28, 104, 30, 2, theme().accent);
    c.text(38, 36, notes[0].app, F14, theme().accent, LEFT);
    c.clip(30, 40, W - 60, 74);
    c.text(38, 62, notes[0].title, F18, WHITE, LEFT);
    c.text(38, 92, notes[0].body, F14, theme().dim, LEFT);
    c.noClip();
  }
  if (now < toastUntil) {
    int w = c.textW(toastText, F18) + 44;
    c.round((W - w) / 2, H - 76, w, 46, 23, rgb(52, 56, 70), 240);
    c.text(W / 2, H - 53, toastText, F18, WHITE);
  }
}

void System::render(uint32_t now) {
  if (!awake) return;
  if (anim != NONE) {
    const uint32_t DUR = 200;
    float t = (now - animStart) / (float)DUR;
    if (t >= 1) { anim = NONE; memcpy(fb, bufB, W * H * 2); hal->flush(fb); dirty = true; return; }
    t = 1 - (1 - t) * (1 - t) * (1 - t);
    if (anim == FROM_RIGHT || anim == FROM_LEFT) {
      int o = (int)(t * W);
      for (int y = 0; y < H; y++) {
        uint16_t* d = fb + y * W;
        const uint16_t *a = bufA + y * W, *b = bufB + y * W;
        if (anim == FROM_RIGHT) { memcpy(d, a + o, (W - o) * 2); memcpy(d + W - o, b, o * 2); }
        else { memcpy(d, b + W - o, o * 2); memcpy(d + o, a, (W - o) * 2); }
      }
    } else {
      int o = (int)(t * H);
      if (anim == FROM_BOTTOM) {
        memcpy(fb, bufA + o * W, (H - o) * W * 2);
        memcpy(fb + (H - o) * W, bufB, o * W * 2);
      } else {
        memcpy(fb, bufB + (H - o) * W, o * W * 2);
        memcpy(fb + o * W, bufA, (H - o) * W * 2);
      }
    }
    hal->flush(fb);
    return;
  }
  static bool overlayWas = false;
  bool overlay = now < toastUntil || now < bannerUntil;
  if (!dirty && overlay == overlayWas && now - lastDraw < top()->refreshMs()) return;
  overlayWas = overlay;
  dirty = false;
  lastDraw = now;
  cv.fb = fb;
  paint(cv);
  hal->flush(fb);
}

}  // namespace os
