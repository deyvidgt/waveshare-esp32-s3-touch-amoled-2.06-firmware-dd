// Motor grafico proprio: RGB565 em framebuffer, anti-aliasing e transparencia.
#pragma once
#include <stdint.h>
#include <stddef.h>

namespace os {

constexpr int W = 410;
constexpr int H = 502;
typedef uint16_t Color;

constexpr Color rgb(uint8_t r, uint8_t g, uint8_t b) {
  return (Color)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}
constexpr Color BLACK = 0x0000, WHITE = 0xFFFF;
Color mix(Color a, Color b, int t);          // t: 0 = a, 255 = b
Color hsv(int h, int s, int v);              // h 0..359, s/v 0..255

struct Glyph { uint32_t off; uint16_t cp; uint8_t w, h; int8_t xo; int16_t yo; uint8_t adv; };
struct Font { const uint8_t* bm; const Glyph* gl; uint16_t count; uint8_t cap; };
extern const Font F14, F18, F24, F34, F52, F64, F120;

enum Align { LEFT, CENTER, RIGHT };

class Canvas {
 public:
  uint16_t* fb = nullptr;
  int cx0 = 0, cy0 = 0, cx1 = W, cy1 = H;   // recorte
  void clip(int x, int y, int w, int h);
  void noClip() { cx0 = 0; cy0 = 0; cx1 = W; cy1 = H; }
  void clear(Color c = BLACK);
  inline void blend(int x, int y, Color c, int a) {
    if (x < cx0 || x >= cx1 || y < cy0 || y >= cy1 || a <= 0) return;
    uint16_t* p = fb + y * W + x;
    *p = a >= 255 ? c : mix(*p, c, a);
  }
  void rect(int x, int y, int w, int h, Color c, int a = 255);
  void round(int x, int y, int w, int h, int r, Color c, int a = 255);
  void roundGrad(int x, int y, int w, int h, int r, Color top, Color bottom);
  void frame(int x, int y, int w, int h, int r, int t, Color c);
  void circle(float x, float y, float r, Color c, int a = 255);
  // angulos em graus, 0 = topo, sentido horario
  void arc(float x, float y, float r, float thick, float a0, float a1, Color c, bool caps = true);
  void ring(float x, float y, float r, float thick, Color c) { arc(x, y, r, thick, 0, 360, c, false); }
  void line(float x0, float y0, float x1, float y1, float width, Color c, int a = 255);
  void tri(float x0, float y0, float x1, float y1, float x2, float y2, Color c);
  int textW(const char* s, const Font& f) const;
  // y = centro vertical das maiusculas
  void text(int x, int y, const char* s, const Font& f, Color c, Align al = CENTER, int a = 255);
  // texto com quebra de linha; devolve a altura usada
  int wrap(int x, int y, int maxW, const char* s, const Font& f, Color c, int maxLines = 4);
};

void polar(float cx, float cy, float deg, float r, float& x, float& y);

}  // namespace os
