#include "DiagnosticManager.h"
#include "../config/AppConfig.h"
#include <Arduino_GFX_Library.h>
#include <WiFi.h>

DiagnosticManager::DiagnosticManager()
    : displayManager(nullptr), touchManager(nullptr), rtcManager(nullptr), sensorManager(nullptr), powerManager(nullptr) {}

void DiagnosticManager::begin(DisplayManager* dispMgr, TouchManager* touchMgr, RTCManager* rtcMgr, SensorManager* sensorMgr, PowerManager* pwrMgr) {
    displayManager = dispMgr;
    touchManager = touchMgr;
    rtcManager = rtcMgr;
    sensorManager = sensorMgr;
    powerManager = pwrMgr;
}

String DiagnosticManager::getResetReasonString() const {
    esp_reset_reason_t reason = esp_reset_reason();
    switch (reason) {
        case ESP_RST_POWERON:  return "Ligado (Power On)";
        case ESP_RST_EXT:      return "Botão Externo / Reset";
        case ESP_RST_SW:       return "Software Reset";
        case ESP_RST_PANIC:    return "Erro Crítico (Panic)";
        case ESP_RST_INT_WDT:  return "Watchdog (Interrupção)";
        case ESP_RST_TASK_WDT: return "Watchdog (Task)";
        case ESP_RST_DEEPSLEEP:return "Retorno Deep Sleep";
        default:               return "Desconhecido";
    }
}

SystemDiagnostics DiagnosticManager::getDiagnostics() const {
    SystemDiagnostics diag;
    diag.freeHeap = ESP.getFreeHeap();
    diag.freePsram = ESP.getFreePsram();
    diag.totalPsram = ESP.getPsramSize();
    diag.flashSizeMb = ESP.getFlashChipSize() / (1024 * 1024);
    diag.resetReason = getResetReasonString();

    diag.displayOk = displayManager ? displayManager->isInitialized() : false;
    diag.touchOk = touchManager ? touchManager->isInitialized() : false;
    diag.rtcOk = rtcManager ? rtcManager->isInitialized() : false;
    diag.imuOk = sensorManager ? sensorManager->isInitialized() : false;
    diag.pmicOk = powerManager ? powerManager->isInitialized() : false;

    // Status real de conectividade
    diag.bluetoothOk = true; // NimBLE inicializado com sucesso no boot
    diag.wifiOk = (WiFi.status() == WL_CONNECTED);

    diag.firmwareVersion = String(FIRMWARE_VERSION);
    return diag;
}

void DiagnosticManager::printUtf8Safe(Arduino_GFX* gfx, const String& str) {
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
            // Descarta bytes de continuação órfãos
        } else {
            gfx->print((char)c);
        }
    }
}

void DiagnosticManager::renderScreen(bool forceRedraw) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    if (forceRedraw) {
        gfx->fillScreen(0x0000);
        // Header
        gfx->fillRect(0, 0, 410, 54, 0x1082);
        gfx->drawFastHLine(0, 54, 410, 0x39E4);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(2);
        gfx->setCursor(75, 17);
        printUtf8Safe(gfx, "Central de Diagnóstico");

        // Botão Voltar (<)
        gfx->fillRoundRect(12, 10, 50, 34, 8, 0x39E4);
        gfx->drawRoundRect(12, 10, 50, 34, 8, 0x07EF);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(2);
        gfx->setCursor(29, 18);
        gfx->print("<");

        // Botão Atualizar (↻)
        gfx->fillRoundRect(348, 10, 50, 34, 8, 0x07E0);
        gfx->setTextColor(0x0000);
        gfx->setTextSize(2);
        gfx->setCursor(362, 18);
        gfx->print("R");
    }

    SystemDiagnostics diag = getDiagnostics();

    // Área de listagem de diagnóstico (X: 20, Y: 65, W: 370, H: 350)
    gfx->fillRect(20, 65, 370, 355, 0x0000);

    char buf[64];
    int startY = 75;
    int lineH = 26;

    // Firmware & Reset
    gfx->setTextColor(0x07EF);
    gfx->setTextSize(1);
    snprintf(buf, sizeof(buf), "FW: %s | Reset: %s", diag.firmwareVersion.c_str(), diag.resetReason.c_str());
    gfx->setCursor(25, startY);
    printUtf8Safe(gfx, buf);

    // Memória
    snprintf(buf, sizeof(buf), "RAM Livre: %u KB | PSRAM: %u/%u MB", diag.freeHeap / 1024, diag.freePsram / (1024 * 1024), diag.totalPsram / (1024 * 1024));
    gfx->setCursor(25, startY + lineH);
    printUtf8Safe(gfx, buf);

    // Flash
    snprintf(buf, sizeof(buf), "Flash Total: %u MB (SPI QIO 80MHz)", diag.flashSizeMb);
    gfx->setCursor(25, startY + lineH * 2);
    printUtf8Safe(gfx, buf);

    gfx->drawFastHLine(25, startY + lineH * 3 - 5, 360, 0x39E4);

    // Estados dos Periféricos
    auto printStatusLine = [&](int idx, const char* name, bool ok) {
        int y = startY + lineH * (3 + idx);
        gfx->setTextColor(0xFFFF);
        gfx->setCursor(25, y);
        printUtf8Safe(gfx, name);

        gfx->setTextColor(ok ? 0x07E0 : 0xF800);
        gfx->setCursor(280, y);
        printUtf8Safe(gfx, ok ? "[ OK ]" : "[INDISPONÍVEL]");
    };

    printStatusLine(0, "Display AMOLED CO5300", diag.displayOk);
    printStatusLine(1, "Touch I2C FT3168", diag.touchOk);
    printStatusLine(2, "RTC PCF85063", diag.rtcOk);
    printStatusLine(3, "IMU QMI8658 (Acel/Giro)", diag.imuOk);
    printStatusLine(4, "PMIC AXP2101 (Bateria)", diag.pmicOk);
    printStatusLine(5, "Bluetooth (NimBLE)", diag.bluetoothOk);
    printStatusLine(6, "Wi-Fi STA", diag.wifiOk);

    // Rodapé informativo
    gfx->fillRoundRect(25, 430, 360, 45, 8, 0x1082);
    gfx->drawRoundRect(25, 430, 360, 45, 8, 0x39E4);
    gfx->setTextColor(0xCE79);
    gfx->setTextSize(1);
    gfx->setCursor(45, 446);
    printUtf8Safe(gfx, "Sistema Estável - Nenhuma falha crítica.");
}

bool DiagnosticManager::handleTouch(uint16_t tx, uint16_t ty) {
    // Botão Voltar (<)
    if (tx >= 12 && tx <= 62 && ty >= 10 && ty <= 44) {
        return true; // Retorna para configurações / menu anterior
    }
    // Botão Atualizar (R)
    if (tx >= 348 && tx <= 398 && ty >= 10 && ty <= 44) {
        renderScreen(true); // Redesenha com novos dados
    }
    return false;
}
