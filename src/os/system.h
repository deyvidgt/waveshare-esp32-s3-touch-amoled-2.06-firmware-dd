// Nucleo do Smartwatch OS V5: telas, gestos, navegacao, dados e servicos.
#pragma once
#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "gfx.h"
#include "hal.h"

namespace os {

#define OS_VERSION "5.0.0"

enum Dir { SW_LEFT, SW_RIGHT, SW_UP, SW_DOWN };
enum Anim { NONE, FROM_RIGHT, FROM_LEFT, FROM_TOP, FROM_BOTTOM };

class Screen {
 public:
  int scroll = 0, maxScroll = 0;
  virtual ~Screen() {}
  virtual void enter() {}
  virtual void leave() {}
  virtual void draw(Canvas& c) = 0;
  virtual void action(int id) { (void)id; }
  virtual void longPress(int id) { (void)id; }
  virtual bool swipe(Dir d) { (void)d; return false; }          // true = tratado
  virtual bool grab(int x, int y) { (void)x; (void)y; return false; }  // captura o toque (jogos, sliders)
  virtual void touch(int x, int y, bool down) { (void)x; (void)y; (void)down; }
  virtual void tick(uint32_t dt) { (void)dt; }
  virtual uint32_t refreshMs() { return 500; }
  virtual bool keepAwake() { return false; }
};

struct Settings {
  uint8_t ver = 3;
  uint8_t brightness = 70, theme = 0, face = 0, timeoutS = 15, volume = 60;
  bool aod = false, h24 = true, raise = true, dnd = false, wifi = false, ble = false;
  uint16_t goal = 8000;
  uint8_t strideCm = 70, weightKg = 70, age = 25, heightCm = 175;
  char bloodType[4] = "O+";
  int8_t tz = -3;
  char name[19] = "";
  char ssid[33] = "", pass[65] = "";
  char otaPass[33] = "";
  char city[32] = "Sao Paulo";
};

struct Alarm { uint8_t hour, min, days; bool on; };  // days: bit0 = domingo; 0 = uma vez
constexpr int MAX_ALARMS = 6;

struct Activity { uint32_t dayKey = 0, steps = 0, activeSec = 0, hist[7] = {0}; };
struct Scores { uint32_t best2048 = 0, snake = 0, bricks = 0, bird = 0, memory = 0, maze = 0, reflex = 0, wins = 0; };

struct Note { char app[20], title[40], body[128]; uint8_t hour, min; };
constexpr int MAX_NOTES = 12;

struct Theme { const char* name; Color accent, accent2, card, dim; };
extern const Theme THEMES[];
extern const int THEME_COUNT;

// Detector de passos: exige uma sequencia ritmada antes de contar (ignora gestos soltos).
struct StepDetector {
  float lp = 1, base = 1;
  bool armed = false;
  uint32_t last = 0;
  int streak = 0;
  int feed(float ax, float ay, float az, uint32_t ms);
};

struct Music { char artist[48] = "", track[64] = ""; bool playing = false; };

class System {
 public:
  Hal* hal = nullptr;
  Canvas cv;
  Settings set;
  Alarm alarms[MAX_ALARMS] = {};
  Activity act;
  Scores scores;
  Note notes[MAX_NOTES];
  int noteCount = 0;
  Music music;
  StepDetector steps;
  float ax = 0, ay = 0, az = 1;
  bool imuOk = false;

  // cronometro e temporizador continuam fora dos apps
  bool swRun = false;
  uint32_t swStart = 0, swAcc = 0, laps[20] = {0};
  int lapCount = 0;
  bool tmRun = false;
  uint32_t tmEnd = 0, tmLeft = 0, tmTotal = 0;

  void begin(Hal* h);
  void loop();

  const Theme& theme() const { return THEMES[set.theme % THEME_COUNT]; }
  void saveSettings() { hal->save("settings", &set, sizeof(set)); }
  void saveAlarms() { hal->save("alarms", alarms, sizeof(alarms)); }
  void saveScores() { hal->save("scores", &scores, sizeof(scores)); }
  void saveActivity() { hal->save("activity", &act, sizeof(act)); }

  // navegacao
  Screen* top() { return stack[depth - 1]; }
  int level() const { return depth; }
  void push(Screen* s, Anim a = FROM_RIGHT);
  void replace(Screen* s, Anim a = NONE);
  void pop(Anim a = FROM_LEFT);
  void home(Anim a = NONE);
  void redraw() { dirty = true; }
  void wake();
  void sleep();
  bool screenOn() const { return awake; }

  // areas tocaveis registradas durante o desenho
  void hit(int x, int y, int w, int h, int id);

  void toast(const char* text);
  void beep(int hz = 1800, int ms = 30) { if (!set.dnd) hal->tone(hz, ms); }
  void addNote(const char* app, const char* title, const char* body);
  void clearNotes() { noteCount = 0; redraw(); }
  void onPhoneLine(const char* line);  // protocolo do Gadgetbridge (Bangle.js)
  void applyRadio();
  uint32_t swElapsed() { return swAcc + (swRun ? hal->ms() - swStart : 0); }
  uint32_t tmRemaining() { return tmRun ? (tmEnd > hal->ms() ? tmEnd - hal->ms() : 0) : tmLeft; }
  uint32_t kcal() const { return (uint32_t)(act.steps * 0.0005f * set.weightKg); }   // estimativa
  float km() const { return act.steps * set.strideCm / 100000.0f; }                  // estimativa

 private:
  static constexpr int MAX_DEPTH = 8, MAX_HITS = 80;
  Screen* stack[MAX_DEPTH];
  int depth = 0;
  struct Hit { int16_t x, y, w, h; int id; } hits[MAX_HITS];
  int hitCount = 0;
  uint16_t *fb = nullptr, *bufA = nullptr, *bufB = nullptr;
  bool dirty = true, awake = true;
  Anim anim = NONE;
  uint32_t animStart = 0, lastDraw = 0, lastActivity = 0, lastLoop = 0, lastSecond = 0, lastImu = 0;
  // toque
  bool down = false, grabbed = false, moved = false, longFired = false, swallow = false;
  int sx = 0, sy = 0, lx = 0, ly = 0, scroll0 = 0;
  float vel = 0;
  uint32_t downAt = 0;
  bool btnWas = false;
  uint32_t btnAt = 0;
  char toastText[64] = "";
  uint32_t toastUntil = 0, bannerUntil = 0;
  float prevAz = 1;
  uint32_t lowAzAt = 0;
  int lastAlarmMinute = -1;

  void handleTouch(uint32_t now);
  void handleButton(uint32_t now);
  void sensors(uint32_t now);
  void everySecond();
  void render(uint32_t now);
  void paint(Canvas& c);
  void transition(Anim a);
  int hitAt(int x, int y);
};

extern System sys;

constexpr int ID_BACK = -100;
constexpr int ID_NONE = -1;

// widgets
void header(Canvas& c, const char* title, bool back = true);
void button(Canvas& c, int x, int y, int w, int h, const char* label, int id, Color bg, Color fg = WHITE, const Font& f = F18);
void toggle(Canvas& c, int x, int y, bool on);
void row(Canvas& c, int y, const char* label, const char* value, int id, int icon = -1);
void toggleRow(Canvas& c, int y, const char* label, bool on, int id);
void progressBar(Canvas& c, int x, int y, int w, int h, float f, Color fg);
void batteryGlyph(Canvas& c, int x, int y, int pct, bool charging);
void icon(Canvas& c, int id, int cx, int cy, float size, Color col);
void formatTime(char* out, size_t n, int h, int m);
void fmtDuration(char* out, size_t n, uint32_t ms, bool tenths);
extern const char* const WEEKDAYS[7];
extern const char* const WEEKDAYS_SHORT[7];
extern const char* const MONTHS[12];
int daysInMonth(int y, int m);
int weekdayOf(int y, int m, int d);

enum Icon {
  IC_CLOCK, IC_ALARM, IC_STOPWATCH, IC_TIMER, IC_CALENDAR, IC_CALC, IC_TORCH, IC_HEART, IC_STEPS, IC_WIND,
  IC_LEVEL, IC_MUSIC, IC_WEATHER, IC_PHONE, IC_GEAR, IC_GAME, IC_BELL, IC_WIFI, IC_BT, IC_MOON,
  IC_SUN, IC_FOCUS, IC_WORLD, IC_PALETTE, IC_INFO, IC_POWER, IC_2048, IC_SNAKE, IC_BRICKS, IC_BIRD,
  IC_CARDS, IC_TICTAC, IC_MAZE, IC_DICE, IC_BOLT, IC_PET, IC_PASSWORD, IC_FILE, IC_VIDEO, IC_LOCK, IC_SUNNY, IC_SATELLITE, IC_BOLT2, IC_MIDI, IC_MIC, IC_SCANNER, IC_CAMERA, IC_DRAW, IC_GALLERY, IC_SPECTRUM, IC_GPS, IC_USER
};

// telas
extern Screen &faceScreen, &facePicker, &aodScreen, &controlScreen, &notesScreen, &widgetScreen, &launcherScreen,
    &gamesScreen, &ringScreen, &settingsScreen, &bootAnimScreen,
    &midiControllerApp, &voiceRecorderApp, &i2cScannerApp, &cameraControlApp, &drawPanelApp, &galleryApp, &specAnalyzerApp,
    &simonSaysApp, &locationApp, &userProfileApp;
Screen* appScreen(int icon);       // app ou jogo pelo icone
void ringStart(const char* title, const char* sub, bool isAlarm);
void keyboardOpen(const char* title, char* target, size_t size, bool secret, void (*done)());

// mostradores
extern const char* const FACE_NAMES[];
extern const int FACE_COUNT;
void drawFace(Canvas& c, int face);
uint32_t faceRefresh(int face);

}  // namespace os
