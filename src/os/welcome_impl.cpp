// Tela de boas-vindas / configuração inicial
#include "system.h"

namespace os {

struct WelcomeScreenImpl : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Bem-vindo", false);
    icon(c, IC_PET, W / 2, 180, 90, th.accent);
    c.text(W / 2, 280, "Smartwatch OS V5", F24, WHITE);
    c.text(W / 2, 320, "Toque em Ajustes para comecar", F14, th.dim);
    button(c, 105, 410, 200, 56, "Concluir", 1, th.accent, BLACK);
  }
  void action(int id) override {
    if (id == 1) {
      snprintf(sys.set.name, sizeof(sys.set.name), "Usuario");
      sys.saveSettings();
      sys.pop(NONE);
    }
  }
} welcomeS;

Screen& welcomeScreen = welcomeS;

} // namespace os
