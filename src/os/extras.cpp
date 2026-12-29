// Utilitários adicionais do Smartwatch OS V6
#include "system.h"
#include <stdlib.h>

namespace os {

struct About : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Sobre");
    char buf[256];
    sys.hal->info(buf, sizeof(buf));
    c.wrap(30, 92, W - 60, buf, F14, WHITE, 12);
  }
} about;

Screen* aboutApp() { return &about; }

} // namespace os
