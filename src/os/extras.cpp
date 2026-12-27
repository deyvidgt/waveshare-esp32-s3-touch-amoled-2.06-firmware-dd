// Utilitários adicionais do Smartwatch OS V5
#include "system.h"
#include <stdlib.h>

namespace os {

struct SatelliteTrackerApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Satélites");
    icon(c, IC_SATELLITE, W / 2, 190, 80, th.dim);
    c.text(W / 2, 290, "Radar de Satélites GPS", F24, WHITE);
    c.text(W / 2, 330, "Nenhum sinal detectado", F14, th.dim);
  }
} satelliteTrackerApp;

struct About : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Sobre");
    char buf[256];
    sys.hal->info(buf, sizeof(buf));
    c.wrap(30, 92, W - 60, buf, F14, WHITE, 12);
  }
} about;

} // namespace os
