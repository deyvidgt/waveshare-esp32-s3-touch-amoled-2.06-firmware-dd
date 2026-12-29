// Aplicativos utilitarios do Smartwatch OS V5
#include "system.h"
#include <stdlib.h>

namespace os {

struct VideoPlayerApp : Screen {
  int formatIdx = 0; // 0: MP4, 1: AVI, 2: WMV, 3: MOV
  bool playing = false;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Vídeo Player");
    icon(c, IC_VIDEO, W / 2, 140, 60, playing ? th.accent : th.dim);

    static const char* formats[4] = {"Formato: .MP4", "Formato: .AVI", "Formato: .WMV", "Formato: .MOV"};
    c.text(W / 2, 220, formats[formatIdx], F18, th.accent);
    c.text(W / 2, 260, "Indisponível nesta versão", F24, WHITE);

    button(c, 30, 330, 160, 56, "Mudar Tipo", 1, th.card, WHITE);
    button(c, 215, 330, 160, 56, playing ? "Pausar" : "Play", 2, th.accent, BLACK);
  }
  void action(int id) override {
    if (id == 1) formatIdx = (formatIdx + 1) % 4;
    if (id == 2) sys.toast("Vídeo: decodificação não implementada");
  }
} videoPlayerApp;

} // namespace os
