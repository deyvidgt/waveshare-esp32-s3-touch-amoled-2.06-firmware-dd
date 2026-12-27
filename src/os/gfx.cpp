#include "gfx.h"
#include <math.h>
#include <string.h>

namespace os {

Color mix(Color a, Color b, int t) {
  if (t <= 0) return a;
  if (t >= 255) return b;
  // mistura os tres canais de uma vez (precisao de 5 bits)
  uint32_t al = (t + 4) >> 3;
  uint32_t x = (a | (a << 16)) & 0x07E0F81F, y = (b | (b << 16)) & 0x07E0F81F;
  uint32_t r = ((((y - x) * al) >> 5) + x) & 0x07E0F81F;
  return (Color)(r | (r >> 16));
}

Color hsv(int h, int s, int v) {
  h = ((h % 360) + 360) % 360;
  int reg = h / 60, f = (h % 60) * 255 / 60;
  int p = v * (255 - s) / 255, q = v * (255 - s * f / 255) / 255, t = v * (255 - s * (255 - f) / 255) / 255;
  switch (reg) {
    case 0: return rgb(v, t, p);
    case 1: return rgb(q, v, p);
    case 2: return rgb(p, v, t);
    case 3: return rgb(p, q, v);
    case 4: return rgb(t, p, v);
    default: return rgb(v, p, q);
  }
}

void polar(float cx, float cy, float deg, float r, float& x, float& y) {
  float a = deg * 0.01745329f;
  x = cx + sinf(a) * r;
  y = cy - cosf(a) * r;
}

void Canvas::clip(int x, int y, int w, int h) {
  cx0 = x < 0 ? 0 : x;
  cy0 = y < 0 ? 0 : y;
  cx1 = x + w > W ? W : x + w;
  cy1 = y + h > H ? H : y + h;
}

void Canvas::clear(Color c) {
  if (c == BLACK) { memset(fb, 0, W * H * 2); return; }
  for (int i = 0; i < W * H; i++) fb[i] = c;
}

void Canvas::rect(int x, int y, int w, int h, Color c, int a) {
  int x0 = x > cx0 ? x : cx0, y0 = y > cy0 ? y : cy0;
  int x1 = x + w < cx1 ? x + w : cx1, y1 = y + h < cy1 ? y + h : cy1;
  for (int j = y0; j < y1; j++) {
    uint16_t* p = fb + j * W + x0;
    for (int i = x0; i < x1; i++, p++) *p = a >= 255 ? c : mix(*p, c, a);
  }
}

// cobertura (0..255) do pixel na coluna i / linha j de um canto de raio r
static inline int cornerCov(int i, int j, int r) {
  float dx = r - i - 0.5f, dy = r - j - 0.5f;
  float d = r - sqrtf(dx * dx + dy * dy) + 0.5f;
  return d <= 0 ? 0 : d >= 1 ? 255 : (int)(d * 255);
}

void Canvas::round(int x, int y, int w, int h, int r, Color c, int a) {
  if (w <= 0 || h <= 0) return;
  if (r * 2 > w) r = w / 2;
  if (r * 2 > h) r = h / 2;
  rect(x, y + r, w, h - 2 * r, c, a);
  for (int j = 0; j < r; j++) {
    rect(x + r, y + j, w - 2 * r, 1, c, a);
    rect(x + r, y + h - 1 - j, w - 2 * r, 1, c, a);
    for (int i = 0; i < r; i++) {
      int k = cornerCov(i, j, r) * a / 255;
      if (!k) continue;
      blend(x + i, y + j, c, k);
      blend(x + w - 1 - i, y + j, c, k);
      blend(x + i, y + h - 1 - j, c, k);
      blend(x + w - 1 - i, y + h - 1 - j, c, k);
    }
  }
}

void Canvas::roundGrad(int x, int y, int w, int h, int r, Color top, Color bottom) {
  if (r * 2 > w) r = w / 2;
  if (r * 2 > h) r = h / 2;
  for (int j = 0; j < h; j++) {
    Color c = mix(top, bottom, h > 1 ? j * 255 / (h - 1) : 0);
    int e = j < r ? j : (j >= h - r ? h - 1 - j : -1);
    if (e < 0) { rect(x, y + j, w, 1, c); continue; }
    rect(x + r, y + j, w - 2 * r, 1, c);
    for (int i = 0; i < r; i++) {
      int k = cornerCov(i, e, r);
      blend(x + i, y + j, c, k);
      blend(x + w - 1 - i, y + j, c, k);
    }
  }
}

void Canvas::frame(int x, int y, int w, int h, int r, int t, Color c) {
  rect(x + r, y, w - 2 * r, t, c);
  rect(x + r, y + h - t, w - 2 * r, t, c);
  rect(x, y + r, t, h - 2 * r, c);
  rect(x + w - t, y + r, t, h - 2 * r, c);
  for (int j = 0; j < r; j++)
    for (int i = 0; i < r; i++) {
      float dx = r - i - 0.5f, dy = r - j - 0.5f, d = sqrtf(dx * dx + dy * dy);
      float cov = fminf(r - d + 0.5f, d - (r - t) + 0.5f);
      if (cov <= 0) continue;
      int k = cov >= 1 ? 255 : (int)(cov * 255);
      blend(x + i, y + j, c, k);
      blend(x + w - 1 - i, y + j, c, k);
      blend(x + i, y + h - 1 - j, c, k);
      blend(x + w - 1 - i, y + h - 1 - j, c, k);
    }
}

void Canvas::circle(float x, float y, float r, Color c, int a) {
  for (int j = (int)(y - r - 1); j <= (int)(y + r + 1); j++) {
    if (j < cy0 || j >= cy1) continue;
    float dy = j + 0.5f - y, q = (r + 0.5f) * (r + 0.5f) - dy * dy;
    if (q <= 0) continue;
    float ext = sqrtf(q);
    for (int i = (int)(x - ext); i <= (int)(x + ext); i++) {
      float dx = i + 0.5f - x, d = r + 0.5f - sqrtf(dx * dx + dy * dy);
      if (d > 0) blend(i, j, c, d >= 1 ? a : (int)(d * a));
    }
  }
}

void Canvas::arc(float x, float y, float r, float thick, float a0, float a1, Color c, bool caps) {
  if (a1 - a0 <= 0.05f) return;
  bool full = a1 - a0 >= 359.9f;
  float ro = r, ri = r - thick;
  for (int j = (int)(y - ro - 1); j <= (int)(y + ro + 1); j++) {
    if (j < cy0 || j >= cy1) continue;
    float dy = j + 0.5f - y, qo = (ro + 0.5f) * (ro + 0.5f) - dy * dy;
    if (qo <= 0) continue;
    int xo = (int)sqrtf(qo) + 1;
    float qi = (ri - 0.5f) * (ri - 0.5f) - dy * dy;
    int xi = (ri > 1 && qi > 0) ? (int)sqrtf(qi) - 1 : -1;
    for (int i = (int)x - xo; i <= (int)x + xo; i++) {
      if (xi > 0 && i > (int)x - xi && i < (int)x + xi) { i = (int)x + xi - 1; continue; }
      float dx = i + 0.5f - x, d = sqrtf(dx * dx + dy * dy);
      float cov = fminf(ro - d + 0.5f, d - ri + 0.5f);
      if (cov <= 0) continue;
      if (!full) {
        float ang = atan2f(dx, -dy) * 57.29578f;
        float rel = fmodf(ang - a0 + 720.0f, 360.0f);
        if (rel > a1 - a0) continue;
      }
      blend(i, j, c, cov >= 1 ? 255 : (int)(cov * 255));
    }
  }
  if (caps && !full) {
    float px, py, m = r - thick / 2;
    polar(x, y, a0, m, px, py); circle(px, py, thick / 2, c);
    polar(x, y, a1, m, px, py); circle(px, py, thick / 2, c);
  }
}

void Canvas::line(float x0, float y0, float x1, float y1, float width, Color c, int a) {
  float hw = width / 2, dx = x1 - x0, dy = y1 - y0, l2 = dx * dx + dy * dy;
  int bx0 = (int)(fminf(x0, x1) - hw - 1), bx1 = (int)(fmaxf(x0, x1) + hw + 1);
  int by0 = (int)(fminf(y0, y1) - hw - 1), by1 = (int)(fmaxf(y0, y1) + hw + 1);
  if (by0 < cy0) by0 = cy0;
  if (by1 >= cy1) by1 = cy1 - 1;
  float len = sqrtf(l2);
  for (int j = by0; j <= by1; j++) {
    int sx = bx0, ex = bx1;
    if (fabsf(dy) > 1 && len > 0) {   // restringe a faixa da linha
      float t = (j + 0.5f - y0) / dy, mid = x0 + t * dx, half = (hw + 1) * len / fabsf(dy) + 1;
      if ((int)(mid - half) > sx) sx = (int)(mid - half);
      if ((int)(mid + half) < ex) ex = (int)(mid + half);
    }
    for (int i = sx; i <= ex; i++) {
      float px = i + 0.5f - x0, py = j + 0.5f - y0;
      float t = l2 > 0 ? (px * dx + py * dy) / l2 : 0;
      t = t < 0 ? 0 : t > 1 ? 1 : t;
      float ex2 = px - t * dx, ey2 = py - t * dy;
      float cov = hw + 0.5f - sqrtf(ex2 * ex2 + ey2 * ey2);
      if (cov > 0) blend(i, j, c, cov >= 1 ? a : (int)(cov * a));
    }
  }
}

void Canvas::tri(float x0, float y0, float x1, float y1, float x2, float y2, Color c) {
  int bx0 = (int)fminf(x0, fminf(x1, x2)), bx1 = (int)fmaxf(x0, fmaxf(x1, x2)) + 1;
  int by0 = (int)fminf(y0, fminf(y1, y2)), by1 = (int)fmaxf(y0, fmaxf(y1, y2)) + 1;
  auto e = [](float ax, float ay, float bx, float by, float px, float py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
  };
  for (int j = by0; j < by1; j++)
    for (int i = bx0; i < bx1; i++) {
      int n = 0;
      for (int s = 0; s < 4; s++) {   // 4 amostras por pixel
        float px = i + 0.25f + 0.5f * (s & 1), py = j + 0.25f + 0.5f * (s >> 1);
        float a = e(x0, y0, x1, y1, px, py), b = e(x1, y1, x2, y2, px, py), d = e(x2, y2, x0, y0, px, py);
        if ((a >= 0 && b >= 0 && d >= 0) || (a <= 0 && b <= 0 && d <= 0)) n++;
      }
      if (n) blend(i, j, c, n * 255 / 4);
    }
}

static uint32_t nextCp(const char*& s) {
  uint8_t c = (uint8_t)*s++;
  if (c < 0x80) return c;
  int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : 1;
  uint32_t cp = c & (0x3F >> n);
  while (n-- && ((uint8_t)*s & 0xC0) == 0x80) cp = (cp << 6) | ((uint8_t)*s++ & 0x3F);
  return cp;
}

static const Glyph* findGlyph(const Font& f, uint32_t cp) {
  int lo = 0, hi = f.count - 1;
  while (lo <= hi) {
    int m = (lo + hi) / 2;
    if (f.gl[m].cp == cp) return &f.gl[m];
    if (f.gl[m].cp < cp) lo = m + 1; else hi = m - 1;
  }
  return nullptr;
}

// F64/F120 tem poucos glifos e nao estao em ordem de codigo: busca linear
static const Glyph* glyph(const Font& f, uint32_t cp) {
  if (f.count < 40) {
    for (int i = 0; i < f.count; i++) if (f.gl[i].cp == cp) return &f.gl[i];
    return nullptr;
  }
  const Glyph* g = findGlyph(f, cp);
  return g ? g : findGlyph(f, '?');
}

int Canvas::textW(const char* s, const Font& f) const {
  int w = 0;
  while (*s) { const Glyph* g = glyph(f, nextCp(s)); if (g) w += g->adv; }
  return w;
}

void Canvas::text(int x, int y, const char* s, const Font& f, Color c, Align al, int a) {
  if (al != LEFT) { int w = textW(s, f); x -= al == CENTER ? w / 2 : w; }
  int base = y + f.cap / 2;
  while (*s) {
    const Glyph* g = glyph(f, nextCp(s));
    if (!g) continue;
    const uint8_t* bm = f.bm + g->off;
    int i = 0;
    for (int j = 0; j < g->h; j++)
      for (int k = 0; k < g->w; k++, i++) {
        int v = (i & 1) ? bm[i >> 1] & 15 : bm[i >> 1] >> 4;
        if (v) blend(x + g->xo + k, base + g->yo + j, c, v * 17 * a / 255);
      }
    x += g->adv;
  }
}

int Canvas::wrap(int x, int y, int maxW, const char* s, const Font& f, Color c, int maxLines) {
  char line[128] = "";
  int lines = 0, lh = f.cap * 2;
  while (*s && lines < maxLines) {
    const char* e = s;
    while (*e && *e != ' ') e++;
    char trial[128];
    size_t l = strlen(line), wl = (size_t)(e - s);
    if (l + wl + 2 >= sizeof(trial)) wl = sizeof(trial) - l - 2;
    memcpy(trial, line, l);
    if (l) trial[l++] = ' ';
    memcpy(trial + l, s, wl);
    trial[l + wl] = 0;
    if (textW(trial, f) > maxW && line[0]) {
      text(x, y + lines * lh, line, f, c, LEFT);
      lines++;
      line[0] = 0;
      continue;
    }
    strcpy(line, trial);
    s = *e ? e + 1 : e;
  }
  if (line[0] && lines < maxLines) { text(x, y + lines * lh, line, f, c, LEFT); lines++; }
  return lines * lh;
}

}  // namespace os
