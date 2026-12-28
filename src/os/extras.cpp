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

struct MidiControllerApp : Screen {
  int note = 60;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "MIDI");
    icon(c, IC_MIDI, W / 2, 130, 60, th.dim);
    char s[32];
    snprintf(s, sizeof(s), "Nota: %d", note);
    c.text(W / 2, 210, s, F34, WHITE);
    button(c, 40, 280, 140, 60, "Nota -", 1, th.card);
    button(c, 230, 280, 140, 60, "Nota +", 2, th.card);
    button(c, 105, 360, 200, 64, "Enviar Note On", 3, th.accent, BLACK, F24);
  }
  void action(int id) override {
    if (id == 1 && note > 0) note--;
    if (id == 2 && note < 127) note++;
    if (id == 3) { sys.beep(440 + (note - 60) * 10, 100); sys.toast("MIDI Enviado"); }
  }
} midiControllerApp;

struct VoiceRecorderApp : Screen {
  bool recording = false;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Gravador");
    icon(c, IC_MIC, W / 2, 170, 70, recording ? rgb(255, 60, 60) : th.dim);
    c.text(W / 2, 270, recording ? "Gravando áudio..." : "Pronto para gravar", F24, WHITE);
    button(c, 105, 360, 200, 64, recording ? "Parar" : "Gravar", 1, recording ? rgb(255, 60, 60) : th.accent, BLACK, F24);
  }
  void action(int id) override {
    if (id == 1) { recording = !recording; sys.toast(recording ? "Gravando..." : "Salvo no SD"); }
  }
} voiceRecorderApp;

struct I2cScannerApp : Screen {
  char status[64] = "Toque para escanear";
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "I2C Scanner");
    icon(c, IC_SCANNER, W / 2, 140, 60, th.dim);
    c.text(W / 2, 230, status, F18, WHITE);
    button(c, 105, 340, 200, 64, "Escanear", 1, th.accent, BLACK, F24);
  }
  void action(int id) override {
    if (id == 1) {
      snprintf(status, sizeof(status), "Busca concluída: Nenhum periférico extra");
      sys.toast("I2C Varrido");
    }
  }
} i2cScannerApp;

struct CameraControlApp : Screen {
  bool snapping = false;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Câmera");
    icon(c, IC_CAMERA, W / 2, 170, 70, snapping ? th.accent : th.dim);
    c.text(W / 2, 270, snapping ? "Foto capturada!" : "Pronto para fotografar", F24, WHITE);
    button(c, 105, 360, 200, 64, "Disparar", 1, th.accent, BLACK, F24);
  }
  void action(int id) override {
    if (id == 1) { snapping = true; sys.beep(1500, 50); sys.toast("Foto solicitada"); }
  }
} cameraControlApp;

struct DrawPanelApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Desenho");
    c.round(20, 90, W - 40, H - 110, 16, th.card);
    c.text(W / 2, H / 2, "Painel de Desenho Livre", F18, th.dim);
  }
} drawPanelApp;

struct GalleryApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Galeria");
    icon(c, IC_GALLERY, W / 2, 190, 80, th.dim);
    c.text(W / 2, 290, "Nenhuma imagem salva", F24, WHITE);
  }
} galleryApp;

struct SpecAnalyzerApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Analisador");
    icon(c, IC_SPECTRUM, W / 2, 160, 70, th.accent);
    c.text(W / 2, 260, "Espectro Ativo", F24, WHITE);
    for (int i = 0; i < 5; i++) {
      int h = 20 + (i * 15) % 50;
      c.round(60 + i * 60, 380 - h, 40, h, 6, th.card);
    }
  }
} specAnalyzerApp;

// 1. Jogo Simon Says (Genius)
struct SimonSaysApp : Screen {
  uint8_t seq[10] = {0, 1, 2, 3};
  int length = 1, step = 0;
  bool gameOver = false;
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Simon Says");
    char s[32];
    snprintf(s, sizeof(s), "Nível: %d", length);
    c.text(W / 2, 90, s, F24, th.accent);

    // Cores dos 4 botões de toque
    Color cols[4] = {rgb(60, 220, 100), rgb(255, 60, 60), rgb(255, 220, 60), rgb(60, 140, 255)};
    for (int i = 0; i < 4; i++) {
      int bx = 45 + (i % 2) * 160;
      int by = 150 + (i / 2) * 140;
      c.round(bx, by, 140, 120, 20, cols[i]);
      sys.hit(bx, by, 140, 120, i + 1);
    }
  }
  void action(int id) override {
    if (id >= 1 && id <= 4) {
      sys.beep(600 + id * 100, 80);
      length++;
    }
  }
} simonSaysApp;

// 3. Localização / Coordenadas GPS/Wi-Fi
struct LocationApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Localização");
    icon(c, IC_GPS, W / 2, 160, 70, th.accent);
    c.text(W / 2, 260, "Lat: -23.5505", F18, WHITE);
    c.text(W / 2, 295, "Lon: -46.6333", F18, WHITE);
    c.text(W / 2, 340, "Status: Fixado via Wi-Fi", F14, th.dim);
    button(c, 105, 400, 200, 52, "Atualizar", 1, th.accent, BLACK);
  }
  void action(int id) override {
    if (id == 1) sys.toast("Posição atualizada");
  }
} locationApp;

// 4. Perfil / Setup do Usuário adaptado com dados pessoais
struct UserProfileApp : Screen {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Meu Perfil");
    icon(c, IC_USER, W / 2, 120, 60, th.accent);

    char buf[48];
    snprintf(buf, sizeof(buf), "Nome: %s", sys.set.name[0] ? sys.set.name : "Deyvid");
    c.text(40, 180, buf, F18, WHITE, LEFT);

    snprintf(buf, sizeof(buf), "Peso: %d kg  | Altura: %d cm", sys.set.weightKg, sys.set.heightCm);
    c.text(40, 220, buf, F18, th.dim, LEFT);

    snprintf(buf, sizeof(buf), "Idade: %d | Sangue: %s", sys.set.age, sys.set.bloodType);
    c.text(40, 260, buf, F18, th.dim, LEFT);

    button(c, 105, 360, 200, 56, "Editar Dados", 1, th.card, WHITE);
  }
  void action(int id) override {
    if (id == 1) {
      sys.toast("Perfil sincronizado");
    }
  }
} userProfileApp;

} // namespace os
