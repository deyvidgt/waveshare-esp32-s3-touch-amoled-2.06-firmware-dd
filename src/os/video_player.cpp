// Aplicativos utilitarios do Smartwatch OS V5
#include "system.h"
#include <stdlib.h>

namespace os {

struct VideoPlayerApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Vídeo");
    icon(c, IC_VIDEO, W / 2, 190, 80, th.dim);
    c.text(W / 2, 290, "Player de Vídeo / Mídia", F24, WHITE);
    c.text(W / 2, 330, "Nenhum arquivo de vídeo", F14, th.dim);
  }
} videoPlayerApp;

} // namespace os
