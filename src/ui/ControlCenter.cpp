#include "ControlCenter.h"
#include <Arduino_GFX_Library.h>

ControlCenter::ControlCenter() : displayManager(nullptr), powerManager(nullptr) {}

void ControlCenter::begin(DisplayManager* dispMgr, PowerManager* pwrMgr) {
    displayManager = dispMgr;
    powerManager = pwrMgr;
}

void ControlCenter::printUtf8Safe(Arduino_GFX* gfx, const String& str) {
    for (size_t i = 0; i < str.length(); i++) {
        unsigned char c = (unsigned char)str[i];
        if (c == 0xC3 && i + 1 < str.length()) {
            unsigned char next = (unsigned char)str[i + 1];
            i++;
            switch (next) {
                case 0xA1: case 0xA0: case 0xA2: case 0xA3: gfx->print('á'); break;
                case 0xA9: case 0xEA: gfx->print('é'); break;
                case 0xAD: gfx->print('í'); break;
                case 0xB3: case 0xB4: case 0xB5: gfx->print('ó'); break;
                case 0xBA: case 0xBC: gfx->print('ú'); break;
                case 0xA7: gfx->print('ç'); break;
                case 0x81: case 0x80: case 0x82: case 0x83: gfx->print('Á'); break;
                case 0x89: case 0xCA: gfx->print('É'); break;
                case 0x8D: gfx->print('Í'); break;
                case 0x93: case 0x94: case 0x95: gfx->print('Ó'); break;
                case 0x9A: case 0x9C: gfx->print('Ú'); break;
                case 0x87: gfx->print('Ç'); break;
                default: gfx->print('?'); break;
            }
        } else if (c == 0xC2 && i + 1 < str.length()) {
            unsigned char next = (unsigned char)str[i + 1];
            i++;
            if (next == 0xB0) gfx->print('°');
            else if (next == 0xAA || next == 0xBA) gfx->print('º');
            else gfx->print('?');
        } else if (c >= 0x80 && c <= 0xBF) {
            // Ignora bytes de continuação órfãos
        } else {
            gfx->print((char)c);
        }
    }
}

void ControlCenter::render(bool wifiState, bool btState, int brightness, bool powerSaving) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    // Fundo Preto AMOLED com painel estilizado central
    gfx->fillScreen(0x0000);
    gfx->fillRect(15, 15, 380, 472, 0x1082);
    gfx->drawRect(15, 15, 380, 472, 0x39E4);

    // Título
    gfx->setTextColor(0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(95, 30);
    printUtf8Safe(gfx, "CENTRAL DE CONTROLE");

    // 1. Status da Bateria Real via PMIC AXP2101
    int battPct = powerManager ? powerManager->getBatteryPercent() : 85;
    bool charging = powerManager ? powerManager->isCharging() : false;
    char battBuf[48];
    snprintf(battBuf, sizeof(battBuf), "Bateria: %d%% %s", battPct, charging ? "[CARREGANDO]" : "[ESTÁVEL]");
    gfx->setTextColor(0x07E0);
    gfx->setTextSize(1);
    gfx->setCursor(45, 68);
    printUtf8Safe(gfx, battBuf);

    // 2. Controles de Sistema (Wi-Fi, Bluetooth, Economia)
    // Botão Wi-Fi (X: 35, Y: 90, W: 160, H: 45)
    gfx->fillRoundRect(35, 90, 160, 45, 8, wifiState ? 0x07E0 : 0x39E4);
    gfx->setTextColor(wifiState ? 0x0000 : 0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(70, 104);
    printUtf8Safe(gfx, wifiState ? "Wi-Fi: ON" : "Wi-Fi: OFF");

    // Botão Bluetooth (X: 215, Y: 90, W: 160, H: 45)
    gfx->fillRoundRect(215, 90, 160, 45, 8, btState ? 0x07EF : 0x39E4);
    gfx->setTextColor(btState ? 0x0000 : 0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(240, 104);
    printUtf8Safe(gfx, btState ? "BT: ON" : "BT: OFF");

    // Botão Economia de Energia (X: 35, Y: 145, W: 340, H: 45)
    gfx->fillRoundRect(35, 145, 340, 45, 8, powerSaving ? 0xFD20 : 0x39E4);
    gfx->setTextColor(0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(65, 159);
    printUtf8Safe(gfx, powerSaving ? "Modo Economia: ATIVO" : "Modo Economia: NORMAL");

    // Controle de Brilho
    char brightBuf[32];
    snprintf(brightBuf, sizeof(brightBuf), "Brilho: %d%%", brightness);
    gfx->setTextColor(0xFFFF);
    gfx->setTextSize(1);
    gfx->setCursor(45, 205);
    printUtf8Safe(gfx, brightBuf);

    // Barra deslizante de brilho (X: 35, Y: 225, W: 340, H: 25)
    gfx->fillRoundRect(35, 225, 340, 25, 6, 0x2104);
    int fillW = (340 * brightness) / 100;
    gfx->fillRoundRect(35, 225, fillW, 25, 6, 0x07EF);

    // 3. Atalhos Rápidos para Aplicativos
    gfx->setTextColor(0x7BEF);
    gfx->setTextSize(1);
    gfx->setCursor(45, 265);
    printUtf8Safe(gfx, "ATALHOS RÁPIDOS");

    const char* shortcuts[6] = {"Alarmes", "Cronômetro", "Temporizador", "Calendário", "Sensores", "Configurações"};
    for (int i = 0; i < 6; i++) {
        int col = i % 2;
        int row = i / 2;
        int bx = 35 + col * 175;
        int by = 285 + row * 52;
        gfx->fillRoundRect(bx, by, 165, 42, 6, 0x39E4);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(1);
        gfx->setCursor(bx + 15, by + 15);
        printUtf8Safe(gfx, shortcuts[i]);
    }

    // Botão Fechar Painel (X: 35, Y: 435, W: 340, H: 40)
    gfx->fillRoundRect(35, 435, 340, 40, 8, 0xF800);
    gfx->setTextColor(0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(145, 446);
    printUtf8Safe(gfx, "FECHAR");
}

int ControlCenter::handleTouch(uint16_t tx, uint16_t ty, bool* wifiState, bool* btState, int* brightness, bool* powerSaving) {
    // Wi-Fi
    if (tx >= 35 && tx <= 195 && ty >= 90 && ty <= 135) {
        *wifiState = !(*wifiState);
        return -1;
    }
    // Bluetooth
    if (tx >= 215 && tx <= 375 && ty >= 90 && ty <= 135) {
        *btState = !(*btState);
        return -1;
    }
    // Economia de Energia
    if (tx >= 35 && tx <= 375 && ty >= 145 && ty <= 190) {
        *powerSaving = !(*powerSaving);
        if (powerManager) powerManager->setPowerSaving(*powerSaving);
        return -1;
    }
    // Brilho
    if (tx >= 35 && tx <= 375 && ty >= 220 && ty <= 255) {
        int relX = tx - 35;
        *brightness = (relX * 100) / 340;
        if (*brightness < 10) *brightness = 10;
        if (*brightness > 100) *brightness = 100;
        return -1;
    }

    // Atalhos: 0:Alarme(STATE_ALARM), 1:Cronômetro(STATE_STOPWATCH), 2:Temporizador(STATE_TIMER), 3:Calendário(STATE_CALENDAR), 4:Sensores(STATE_SENSORS), 5:Configurações(STATE_SETTINGS)
    const int appStates[6] = {5, 3, 4, 2, 7, 6};
    for (int i = 0; i < 6; i++) {
        int col = i % 2;
        int row = i / 2;
        int bx = 35 + col * 175;
        int by = 285 + row * 52;
        if (tx >= bx && tx <= bx + 165 && ty >= by && ty <= by + 42) {
            return appStates[i];
        }
    }

    // Fechar
    if (tx >= 35 && tx <= 375 && ty >= 435 && ty <= 475) {
        return -2;
    }

    return -1;
}
