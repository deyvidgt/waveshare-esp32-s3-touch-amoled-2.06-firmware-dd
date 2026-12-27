// Configuracoes.
#include "system.h"
#include "../hardware/VibrationManager.h"

namespace os {

static void stepper(Canvas& c, int y, const char* label, const char* value, int idMinus) {
  const Theme& th = sys.theme();
  c.round(20, y, W - 40, 100, 28, th.card);
  c.text(W / 2, y + 26, label, F14, th.dim);
  c.text(W / 2, y + 66, value, F34, WHITE);
  button(c, 34, y + 30, 68, 58, "-", idMinus, rgb(62, 66, 82), WHITE, F34);
  button(c, W - 102, y + 30, 68, 58, "+", idMinus + 1, rgb(62, 66, 82), WHITE, F34);
}
static int clampi(int v, int a, int b) { return v < a ? a : v > b ? b : v; }

struct Page : Screen {
  void fit(int bottom) { maxScroll = bottom + scroll + 24 - H; if (maxScroll < 0) maxScroll = 0; }
  void leave() override { sys.saveSettings(); }
};

struct DisplayPage : Page {
  void draw(Canvas& c) override {
    Settings& s = sys.set;
    char v[24];
    int y = 80 - scroll;
    snprintf(v, sizeof(v), "%d%%", s.brightness);
    stepper(c, y, "Brilho", v, 1);
    snprintf(v, sizeof(v), "%d s", s.timeoutS);
    stepper(c, y + 108, "Apagar a tela ap\u00f3s", v, 3);
    toggleRow(c, y + 216, "Sempre ativo (AOD)", s.aod, 5);
    toggleRow(c, y + 292, "Levantar para acender", s.raise, 6);
    toggleRow(c, y + 368, "Formato 24 horas", s.h24, 7);
    fit(y + 436);
    header(c, "Tela");
  }
  void action(int id) override {
    Settings& s = sys.set;
    if (id == 1) s.brightness = clampi(s.brightness - 10, 5, 100);
    if (id == 2) s.brightness = clampi(s.brightness + 10, 5, 100);
    if (id == 3) s.timeoutS = clampi(s.timeoutS - 5, 5, 120);
    if (id == 4) s.timeoutS = clampi(s.timeoutS + 5, 5, 120);
    if (id == 5) s.aod = !s.aod;
    if (id == 6) s.raise = !s.raise;
    if (id == 7) s.h24 = !s.h24;
    sys.hal->brightness(s.brightness);
  }
} displayPage;

struct ThemePage : Page {
  void draw(Canvas& c) override {
    for (int i = 0; i < THEME_COUNT; i++) {
      const Theme& t = THEMES[i];
      int x = 18 + (i % 2) * 192, y = 82 + (i / 2) * 118 - scroll;
      c.round(x, y, 182, 108, 30, t.card);
      c.roundGrad(x + 20, y + 18, 142, 40, 20, t.accent, t.accent2);
      c.text(x + 91, y + 82, t.name, F18, WHITE);
      if (i == sys.set.theme) c.frame(x, y, 182, 108, 30, 4, t.accent);
      sys.hit(x, y, 182, 108, i);
    }
    fit(82 + 4 * 118 - scroll);
    header(c, "Temas");
  }
  void action(int id) override { if (id >= 0) sys.set.theme = id; }
} themePage;

struct TimePage : Page {
  DateTime t;
  void enter() override { t = sys.hal->now(); }
  void draw(Canvas& c) override {
    char v[24];
    int y = 80 - scroll;
    snprintf(v, sizeof(v), "%02d", t.hour); stepper(c, y, "Hora", v, 1);
    snprintf(v, sizeof(v), "%02d", t.min); stepper(c, y + 108, "Minuto", v, 3);
    snprintf(v, sizeof(v), "%d", t.day); stepper(c, y + 216, "Dia", v, 5);
    snprintf(v, sizeof(v), "%s", MONTHS[t.month - 1]); stepper(c, y + 324, "M\u00eas", v, 7);
    snprintf(v, sizeof(v), "%d", t.year); stepper(c, y + 432, "Ano", v, 9);
    snprintf(v, sizeof(v), "UTC%+d", sys.set.tz); stepper(c, y + 540, "Fuso hor\u00e1rio", v, 11);
    button(c, 60, y + 656, 290, 66, "Salvar data e hora", 13, sys.theme().accent, BLACK);
    fit(y + 722);
    header(c, "Data e hora");
  }
  void action(int id) override {
    if (id == 1) t.hour = (t.hour + 23) % 24;
    if (id == 2) t.hour = (t.hour + 1) % 24;
    if (id == 3) t.min = (t.min + 59) % 60;
    if (id == 4) t.min = (t.min + 1) % 60;
    if (id == 5) t.day = t.day > 1 ? t.day - 1 : 31;
    if (id == 6) t.day = t.day < 31 ? t.day + 1 : 1;
    if (id == 7) t.month = t.month > 1 ? t.month - 1 : 12;
    if (id == 8) t.month = t.month < 12 ? t.month + 1 : 1;
    if (id == 9) t.year = clampi(t.year - 1, 2025, 2099);
    if (id == 10) t.year = clampi(t.year + 1, 2025, 2099);
    if (id == 11) sys.set.tz = clampi(sys.set.tz - 1, -12, 14);
    if (id == 12) sys.set.tz = clampi(sys.set.tz + 1, -12, 14);
    if (id == 13) {
      t.day = clampi(t.day, 1, daysInMonth(t.year, t.month));
      t.sec = 0;
      t.wday = weekdayOf(t.year, t.month, t.day);
      sys.hal->setTime(t);
      sys.toast("Data e hora salvas");
      sys.pop();
    }
  }
} timePage;

struct SoundPage : Page {
  void draw(Canvas& c) override {
    char v[24];
    snprintf(v, sizeof(v), "%d%%", sys.set.volume);
    stepper(c, 90, "Volume", v, 1);
    toggleRow(c, 200, "N\u00e3o perturbe", sys.set.dnd, 3);
    button(c, 105, 300, 200, 54, "Testar som", 4, sys.theme().accent, BLACK);
    button(c, 105, 370, 200, 54, "Testar vibra\u00e7\u00e3o", 5, sys.theme().accent2, BLACK);
    fit(440);
    header(c, "Sons e Vibra\u00e7\u00e3o");
  }
  void action(int id) override {
    if (id == 1) sys.set.volume = clampi(sys.set.volume - 10, 0, 100);
    if (id == 2) sys.set.volume = clampi(sys.set.volume + 10, 0, 100);
    if (id == 3) sys.set.dnd = !sys.set.dnd;
    sys.hal->volume(sys.set.volume);
    if (id == 4) sys.hal->tone(1500, 150);
    if (id == 5) {
      VibrationManager::pulse(400);
      sys.toast("Vibra\u00e7\u00e3o testada!");
    }
  }
} soundPage;

struct WifiPage : Page {
  WifiNet nets[12];
  int n = -2;   // -2 = sem busca
  static void connectNow() { sys.set.wifi = true; sys.saveSettings(); sys.applyRadio(); sys.toast("Conectando..."); }
  void enter() override { n = -2; }
  uint32_t refreshMs() override { return 400; }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    int y = 80 - scroll;
    toggleRow(c, y, "Wi-Fi", sys.set.wifi, 1);
    c.text(W / 2, y + 88, sys.hal->wifiInfo(), F14, th.dim);
    button(c, 90, y + 106, 230, 54, "Procurar redes", 2, th.accent, BLACK);
    y += 176;
    if (n == -1) n = sys.hal->wifiResults(nets, 12);
    if (n == -1) c.text(W / 2, y + 30, "Procurando...", F18, WHITE);
    if (n == 0) c.text(W / 2, y + 30, "Nenhuma rede encontrada", F18, th.dim);
    for (int i = 0; i < n; i++, y += 76) {
      char sub[40];
      snprintf(sub, sizeof(sub), "%d dBm%s", nets[i].rssi, nets[i].locked ? "  \u2022  protegida" : "");
      row(c, y, nets[i].ssid, sub, 10 + i, IC_WIFI);
    }
    fit(y);
    header(c, "Wi-Fi");
  }
  void action(int id) override {
    Settings& s = sys.set;
    if (id == 1) { s.wifi = !s.wifi; sys.applyRadio(); }
    if (id == 2) { sys.hal->wifiScan(); n = -1; }
    if (id >= 10) {
      WifiNet& w = nets[id - 10];
      snprintf(s.ssid, sizeof(s.ssid), "%s", w.ssid);
      s.pass[0] = 0;
      if (w.locked) keyboardOpen("Senha do Wi-Fi", s.pass, sizeof(s.pass), true, connectNow);
      else connectNow();
    }
  }
} wifiPage;

struct BlePage : Page {
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    toggleRow(c, 82, "Bluetooth", sys.set.ble, 1);
    c.text(W / 2, 176, sys.hal->bleConnected() ? "Celular conectado" : sys.set.ble ? "Vis\u00edvel como Smartwatch_OS" : "Desligado", F18, sys.theme().accent);
    c.round(20, 204, W - 40, 250, 30, th.card);
    c.wrap(42, 236, W - 80, "Ative o BLE e conecte por um app compativel com o protocolo Gadgetbridge. O app companion ainda precisa ser validado.", F18, WHITE, 8);
    header(c, "Bluetooth");
  }
  void action(int id) override { if (id == 1) { sys.set.ble = !sys.set.ble; sys.applyRadio(); } }
} blePage;

struct HealthPage : Page {
  void draw(Canvas& c) override {
    char v[24];
    snprintf(v, sizeof(v), "%u", sys.set.goal); stepper(c, 82, "Meta di\u00e1ria de passos", v, 1);
    snprintf(v, sizeof(v), "%d cm", sys.set.strideCm); stepper(c, 192, "Comprimento da passada", v, 3);
    snprintf(v, sizeof(v), "%d kg", sys.set.weightKg); stepper(c, 302, "Peso (para calorias)", v, 5);
    c.text(W / 2, 438, "Dist\u00e2ncia e calorias s\u00e3o estimativas", F14, sys.theme().dim);
    header(c, "Atividade");
  }
  void action(int id) override {
    Settings& s = sys.set;
    if (id == 1) s.goal = clampi(s.goal - 500, 1000, 40000);
    if (id == 2) s.goal = clampi(s.goal + 500, 1000, 40000);
    if (id == 3) s.strideCm = clampi(s.strideCm - 1, 30, 130);
    if (id == 4) s.strideCm = clampi(s.strideCm + 1, 30, 130);
    if (id == 5) s.weightKg = clampi(s.weightKg - 1, 25, 250);
    if (id == 6) s.weightKg = clampi(s.weightKg + 1, 25, 250);
  }
} healthPage;

struct OtaPage : Page {
  bool on = false;
  static void passDone() { sys.saveSettings(); if (strlen(sys.set.otaPass) < 8) sys.toast("Use 8 caracteres ou mais"); }
  uint32_t refreshMs() override { return 400; }
  bool keepAwake() override { return on; }
  void leave() override {   // OTA so fica aberto enquanto esta tela esta visivel
    if (on) { on = false; sys.hal->ota(false, ""); }
    sys.saveSettings();
  }
  void draw(Canvas& c) override {
    const Theme& th = sys.theme();
    header(c, "Atualizar (OTA)");
    row(c, 84, "Definir senha", sys.set.otaPass[0] ? "senha definida" : "nenhuma senha", 1, IC_GEAR);
    toggleRow(c, 160, "Receber atualiza\u00e7\u00e3o", on, 2);
    c.text(W / 2, 262, sys.hal->otaStatus(), F18, th.accent);
    c.round(20, 290, W - 40, 180, 30, th.card);
    c.wrap(42, 322, W - 80, "Com o Wi-Fi conectado, o rel\u00f3gio aparece na Arduino IDE como porta de rede. A senha que voc\u00ea definir ser\u00e1 pedida no envio.", F18, WHITE, 5);
  }
  void action(int id) override {
    if (id == ID_BACK) return;
    if (id == 1) { keyboardOpen("Senha do OTA", sys.set.otaPass, sizeof(sys.set.otaPass), true, passDone); return; }
    if (id == 2) {
      if (!on && strlen(sys.set.otaPass) < 8) { sys.toast("Defina uma senha (8+)"); return; }
      if (!on && !sys.hal->wifiConnected()) { sys.toast("Conecte o Wi-Fi antes"); return; }
      on = !on;
      sys.hal->ota(on, sys.set.otaPass);
    }
  }
} otaPage;

struct SystemPage : Page {
  uint32_t armed = 0;
  void draw(Canvas& c) override {
    row(c, 84, "Sobre o rel\u00f3gio", "hardware e mem\u00f3ria", 1, IC_INFO);
    row(c, 160, "Desligar", "o bot\u00e3o lateral liga", 2, IC_POWER);
    row(c, 236, "Restaurar padr\u00f5es", "apaga s\u00f3 as prefer\u00eancias", 3, IC_GEAR);
    header(c, "Sistema");
  }
  void action(int id) override {
    if (id == 1) sys.push(appScreen(IC_INFO));
    if (id == 2) { sys.saveActivity(); sys.saveSettings(); sys.hal->powerOff(); }
    if (id == 3) {
      if (armed && sys.hal->ms() - armed < 3000) sys.hal->factoryReset();
      else { armed = sys.hal->ms(); sys.toast("Toque de novo para apagar"); }
    }
  }
} systemPage;

static void nameDone() { sys.saveSettings(); }

struct SettingsRoot : Screen {
  int keep = 0;
  void enter() override { scroll = keep; }
  void leave() override { keep = scroll; }
  void draw(Canvas& c) override {
    Settings& s = sys.set;
    int y = 80 - scroll;
    auto R = [&](const char* l, const char* v, int id, int ic) { row(c, y, l, v, id, ic); y += 76; };
    R("Meu perfil", s.name, 1, IC_PET);
    R("Tela", "brilho, tempo, AOD", 2, IC_SUN);
    R("Mostrador", FACE_NAMES[s.face % FACE_COUNT], 3, IC_CLOCK);
    R("Tema", sys.theme().name, 4, IC_PALETTE);
    R("Data e hora", "rel\u00f3gio e fuso", 5, IC_CALENDAR);
    R("Sons", s.dnd ? "n\u00e3o perturbe" : "volume", 6, IC_MUSIC);
    R("Wi-Fi", s.wifi ? (s.ssid[0] ? s.ssid : "ligado") : "desligado", 7, IC_WIFI);
    R("Bluetooth", s.ble ? "ligado" : "desligado", 8, IC_BT);
    R("Atividade", "meta, passada, peso", 9, IC_STEPS);
    R("Atualizar (OTA)", "pela rede Wi-Fi", 10, IC_BOLT);
    R("Sistema", "sobre, desligar, restaurar", 11, IC_GEAR);
    maxScroll = y + scroll + 20 - H;
    header(c, "Ajustes");
  }
  void action(int id) override {
    keep = scroll;
    static Screen* const P[] = {&displayPage, nullptr, &themePage, &timePage, &soundPage, &wifiPage, &blePage, &healthPage, &otaPage, &systemPage};
    if (id == 1) keyboardOpen("Seu nome", sys.set.name, sizeof(sys.set.name), false, nameDone);
    else if (id == 3) sys.push(&facePicker);
    else if (id >= 2 && id <= 11) sys.push(P[id - 2]);
  }
} settingsRoot;

Screen& settingsScreen = settingsRoot;

}  // namespace os
