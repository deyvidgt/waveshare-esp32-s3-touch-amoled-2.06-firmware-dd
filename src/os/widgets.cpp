#include "system.h"

namespace os {

void header(Canvas& c, const char* title, bool back) {
  c.rect(0, 0, W, 72, BLACK);
  if (back) {
    c.circle(46, 40, 22, sys.theme().card);
    c.line(50, 31, 41, 40, 3.5f, WHITE);
    c.line(41, 40, 50, 49, 3.5f, WHITE);
    sys.hit(0, 0, 90, 76, ID_BACK);
  }
  c.text(W / 2, 40, title, F24, WHITE);
}

void button(Canvas& c, int x, int y, int w, int h, const char* label, int id, Color bg, Color fg, const Font& f) {
  c.round(x, y, w, h, h / 2 < 26 ? h / 2 : 26, bg);
  c.text(x + w / 2, y + h / 2, label, f, fg);
  sys.hit(x, y, w, h, id);
}

void toggle(Canvas& c, int x, int y, bool on) {
  c.round(x, y, 62, 34, 17, on ? sys.theme().accent : rgb(60, 62, 72));
  c.circle(on ? x + 45 : x + 17, y + 17, 13, WHITE);
}

void row(Canvas& c, int y, const char* label, const char* value, int id, int ic) {
  c.round(20, y, W - 40, 68, 24, sys.theme().card);
  int tx = 42;
  if (ic >= 0) { icon(c, ic, 54, y + 34, 30, sys.theme().accent); tx = 84; }
  if (value && value[0]) {
    c.text(tx, y + 23, label, F18, WHITE, LEFT);
    c.text(tx, y + 49, value, F14, sys.theme().dim, LEFT);
  } else {
    c.text(tx, y + 34, label, F18, WHITE, LEFT);
  }
  sys.hit(20, y, W - 40, 68, id);
}

void toggleRow(Canvas& c, int y, const char* label, bool on, int id) {
  c.round(20, y, W - 40, 68, 24, sys.theme().card);
  c.text(42, y + 34, label, F18, WHITE, LEFT);
  toggle(c, W - 102, y + 17, on);
  sys.hit(20, y, W - 40, 68, id);
}

void progressBar(Canvas& c, int x, int y, int w, int h, float f, Color fg) {
  f = f < 0 ? 0 : f > 1 ? 1 : f;
  c.round(x, y, w, h, h / 2, rgb(45, 47, 58));
  if (f > 0) c.round(x, y, f * w < h ? h : (int)(f * w), h, h / 2, fg);
}

void batteryGlyph(Canvas& c, int x, int y, int pct, bool charging) {
  c.frame(x, y, 34, 18, 5, 2, sys.theme().accent2);
  c.rect(x + 35, y + 5, 3, 8, sys.theme().accent2);
  Color col = charging ? rgb(60, 220, 110) : pct >= 0 && pct <= 15 ? rgb(255, 70, 70) : WHITE;
  if (pct > 0) c.round(x + 4, y + 4, 26 * pct / 100 + 1, 10, 2, col);
  if (charging) { c.tri(x + 19, y + 1, x + 12, y + 11, x + 18, y + 11, BLACK); c.tri(x + 17, y + 7, x + 23, y + 7, x + 16, y + 17, BLACK); }
}

// Icones vetoriais proprios, desenhados em uma grade de 24 unidades.
void icon(Canvas& c, int id, int cx, int cy, float size, Color col) {
  float u = size / 24.0f, w = 2.4f * u;
  auto L = [&](float x0, float y0, float x1, float y1) { c.line(cx + x0 * u, cy + y0 * u, cx + x1 * u, cy + y1 * u, w, col); };
  auto O = [&](float x, float y, float r) { c.circle(cx + x * u, cy + y * u, r * u, col); };
  auto R = [&](float x, float y, float r) { c.arc(cx + x * u, cy + y * u, r * u, w, 0, 360, col, false); };
  auto A = [&](float x, float y, float r, float a0, float a1) { c.arc(cx + x * u, cy + y * u, r * u, w, a0, a1, col); };
  auto B = [&](float x, float y, float bw, float bh, float r) { c.round(cx + x * u, cy + y * u, bw * u + 0.5f, bh * u + 0.5f, r * u, col); };
  auto FR = [&](float x, float y, float bw, float bh, float r) { c.frame(cx + x * u, cy + y * u, bw * u, bh * u, r * u, w > 1.5f ? (int)w : 2, col); };
  auto T = [&](float x0, float y0, float x1, float y1, float x2, float y2) {
    c.tri(cx + x0 * u, cy + y0 * u, cx + x1 * u, cy + y1 * u, cx + x2 * u, cy + y2 * u, col);
  };
  switch (id) {
    case IC_CLOCK: R(0, 0, 11); L(0, -6, 0, 0); L(0, 0, 4, 3); break;
    case IC_ALARM: R(0, 1, 9); L(0, -3, 0, 1); L(0, 1, 3, 3); L(-10, -7, -6, -11); L(10, -7, 6, -11); break;
    case IC_STOPWATCH: R(0, 2, 9); L(0, -10, 0, -7); L(-3, -11, 3, -11); L(0, 2, 4, -2); break;
    case IC_TIMER: L(-7, -10, 7, -10); L(-7, 10, 7, 10); L(-6, -10, 6, 10); L(6, -10, -6, 10); T(-5, 10, 5, 10, 0, 3); break;
    case IC_CALENDAR: FR(-10, -8, 20, 18, 4); L(-10, -3, 10, -3); L(-5, -11, -5, -7); L(5, -11, 5, -7); O(-4, 3, 1.8f); O(3, 3, 1.8f); break;
    case IC_CALC: FR(-9, -11, 18, 22, 4); B(-5, -7, 10, 4, 1); O(-4, 2, 1.6f); O(0, 2, 1.6f); O(4, 2, 1.6f); O(-4, 6.5f, 1.6f); O(0, 6.5f, 1.6f); O(4, 6.5f, 1.6f); break;
    case IC_TORCH: B(-6, -11, 12, 5, 1); T(-6, -6, 6, -6, 3, -1); T(-6, -6, 3, -1, -3, -1); B(-3, -2, 6, 13, 2); break;
    case IC_HEART: O(-4.5f, -3, 5.6f); O(4.5f, -3, 5.6f); T(-9.6f, -0.6f, 9.6f, -0.6f, 0, 10); break;
    case IC_STEPS: B(-8, -10, 7, 12, 3.5f); O(-4.5f, 6, 2.8f); B(1, -4, 7, 12, 3.5f); O(4.5f, 11, 2.4f); break;
    case IC_WIND: L(-10, -4, 3, -4); A(3, -7, 3, 270, 180 + 360); L(-10, 1, 8, 1); A(7, 4, 3.5f, 0, 210); L(-10, 6, 0, 6); break;
    case IC_LEVEL: R(0, 0, 11); O(2, -2, 4); L(-11, 0, -7, 0); L(7, 0, 11, 0); break;
    case IC_MUSIC: O(-6, 7, 4); O(6, 4, 4); L(-3, 7, -3, -8); L(9, 4, 9, -11); L(-3, -8, 9, -11); break;
    case IC_WEATHER: O(4, -5, 5); O(-5, 4, 5); O(1, 1, 6.5f); O(7, 4, 4.5f); B(-6, 3, 14, 6, 2); break;
    case IC_PHONE: FR(-7, -11, 14, 22, 4); L(-2, 7, 2, 7); break;
    case IC_GEAR: R(0, 0, 7); for (int i = 0; i < 8; i++) { float a = i * 0.7854f; L(7.5f * cosf(a), 7.5f * sinf(a), 10.5f * cosf(a), 10.5f * sinf(a)); } break;
    case IC_GAME: B(-11, -6, 22, 13, 6); c.line(cx - 8 * u, cy, cx - 3 * u, cy, w, BLACK); c.line(cx - 5.5f * u, cy - 2.5f * u, cx - 5.5f * u, cy + 2.5f * u, w, BLACK); c.circle(cx + 4 * u, cy + u, 1.7f * u, BLACK); c.circle(cx + 7.5f * u, cy - 2 * u, 1.7f * u, BLACK); break;
    case IC_BELL: A(0, -2, 7, 270, 450); L(-6, -2, -7, 6); L(6, -2, 7, 6); L(-9, 7, 9, 7); O(0, 10, 2); O(0, -10, 2); break;
    case IC_WIFI: A(0, 7, 16, 315, 405); A(0, 7, 10, 315, 405); O(0, 6, 2.6f); break;
    case IC_BT: L(0, -11, 0, 11); L(0, -11, 6, -5); L(6, -5, -6, 6); L(0, 11, 6, 5); L(6, 5, -6, -6); break;
    case IC_MOON: for (int i = 0; i < 1; i++) { c.circle(cx, cy, 10 * u, col); c.circle(cx + 5 * u, cy - 4 * u, 8.5f * u, BLACK); } break;
    case IC_SUN: O(0, 0, 5); for (int i = 0; i < 8; i++) { float a = i * 0.7854f; L(8 * cosf(a), 8 * sinf(a), 11 * cosf(a), 11 * sinf(a)); } break;
    case IC_FOCUS: R(0, 0, 11); R(0, 0, 6); O(0, 0, 2); break;
    case IC_WORLD: R(0, 0, 11); L(-10, 0, 10, 0); A(9, 0, 14, 225, 315); A(-9, 0, 14, 45, 135); break;
    case IC_PALETTE: R(0, 0, 11); O(-5, -3, 2.3f); O(0, -6, 2.3f); O(5, -3, 2.3f); O(3, 5, 3); break;
    case IC_INFO: R(0, 0, 11); O(0, -5, 1.8f); L(0, -1, 0, 6); break;
    case IC_POWER: A(0, 1, 10, 35, 325); L(0, -11, 0, -1); break;
    case IC_2048: B(-10, -10, 9, 9, 2); B(1, -10, 9, 9, 2); B(-10, 1, 9, 9, 2); FR(1, 1, 9, 9, 2); break;
    case IC_SNAKE: L(-9, 8, 3, 8); L(3, 8, 3, 0); L(3, 0, -6, 0); L(-6, 0, -6, -8); L(-6, -8, 5, -8); O(7, -8, 3); break;
    case IC_BRICKS: B(-11, -10, 10, 5, 1); B(1, -10, 10, 5, 1); B(-6, -3, 12, 5, 1); O(2, 5, 2.5f); B(-7, 9, 14, 3, 1); break;
    case IC_BIRD: O(-1, 0, 8); O(3, -3, 2.2f); c.circle(cx + 3.6f * u, cy - 3 * u, u, BLACK); T(6, -1, 12, 1, 6, 4); T(-11, -5, -3, 0, -9, 4); break;
    case IC_CARDS: FR(-11, -8, 12, 17, 3); B(-2, -10, 13, 18, 3); c.circle(cx + 4.5f * u, cy - u, 3 * u, BLACK); break;
    case IC_TICTAC: L(-4, -11, -4, 11); L(4, -11, 4, 11); L(-11, -4, 11, -4); L(-11, 4, 11, 4); break;
    case IC_MAZE: FR(-11, -11, 22, 22, 4); L(-10, -3, 3, -3); L(-3, 4, 10, 4); O(5, -7, 2.2f); break;
    case IC_DICE: FR(-10, -10, 20, 20, 5); O(-4, -4, 2.1f); O(0, 0, 2.1f); O(4, 4, 2.1f); break;
    case IC_BOLT: T(2, -12, -8, 2, 1, 2); T(-2, 12, 8, -2, -1, -2); break;
    case IC_PET: O(0, 2, 9); T(-9, -10, -8, 0, -2, -6); T(9, -10, 8, 0, 2, -6); c.circle(cx - 3 * u, cy + u, 1.7f * u, BLACK); c.circle(cx + 3 * u, cy + u, 1.7f * u, BLACK); break;
    case IC_MIDI: FR(-10, -8, 20, 16, 3); L(-6, -4, -6, 4); L(-2, -4, -2, 4); L(2, -4, 2, 4); L(6, -4, 6, 4); break;
    case IC_MIC: B(-4, -10, 8, 12, 4); A(0, -2, 8, 0, 180); L(0, 6, 0, 10); L(-5, 10, 5, 10); break;
    case IC_SIMON: B(-10, -10, 9, 9, 2); B(1, -10, 9, 9, 2); B(-10, 1, 9, 9, 2); B(1, 1, 9, 9, 2); break;
    case IC_MP3: O(0, 0, 10); T(-3, -5, -3, 5, 6, 0); break;
    case IC_SCANNER: FR(-10, -10, 20, 20, 3); L(-6, -6, -2, -6); L(-6, -6, -6, -2); L(6, -6, 2, -6); L(6, -6, 6, -2); L(-6, 6, -2, 6); L(-6, 6, -6, 2); L(6, 6, 2, 6); L(6, 6, 6, 2); break;
    case IC_CAMERA: FR(-10, -7, 20, 15, 3); O(0, 1, 4.5f); T(-3, -7, 3, -7, 0, -10); break;
    case IC_DRAW: FR(-10, -10, 20, 20, 3); L(-6, 6, 6, -6); L(2, -8, 6, -4); break;
    case IC_GALLERY: FR(-10, -8, 20, 16, 3); O(-4, -2, 2.5f); T(-10, 5, 0, -3, 10, 5); break;
    case IC_SPECTRUM: L(-8, 8, -8, -6); L(-3, 8, -3, -2); L(2, 8, 2, 2); L(7, 8, 7, -8); break;
    case IC_GPS: O(0, 0, 9); O(0, 0, 3); L(0, -9, 0, -5); L(0, 5, 0, 9); L(-9, 0, -5, 0); L(5, 0, 9, 0); break;
    case IC_USER: O(0, -4, 4); A(0, 10, 8, 200, 340); break;
    case IC_FILE: FR(-10, -7, 20, 16, 3); L(-10, -3, 10, -3); L(-6, -7, -2, -11); L(-2, -11, 4, -11); break;
    case IC_VIDEO: FR(-10, -7, 20, 16, 3); T(-3, -5, -3, 5, 6, 0); break;
  }
}

}  // namespace os
