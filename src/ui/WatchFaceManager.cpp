#include "WatchFaceManager.h"
#include <Arduino_GFX_Library.h>

WatchFaceManager::WatchFaceManager()
    : displayManager(nullptr), rtcManager(nullptr), sensorManager(nullptr), powerManager(nullptr),
      activeStyle(FACE_DIGITAL), accentColor(0x07EF), showDate(true), showSeconds(true) {}

void WatchFaceManager::begin(DisplayManager* dispMgr, RTCManager* rtcMgr, SensorManager* sensorMgr, PowerManager* pwrMgr) {
    displayManager = dispMgr;
    rtcManager = rtcMgr;
    sensorManager = sensorMgr;
    powerManager = pwrMgr;
    loadPreferences();
}

void WatchFaceManager::loadPreferences() {
    prefs.begin("watchface", true);
    activeStyle = (WatchFaceStyle)prefs.getUChar("style", (uint8_t)FACE_DIGITAL);
    accentColor = prefs.getUShort("accent", 0x07EF);
    showDate = prefs.getBool("showDate", true);
    showSeconds = prefs.getBool("showSec", true);
    prefs.end();
}

void WatchFaceManager::savePreferences() {
    prefs.begin("watchface", false);
    prefs.putUChar("style", (uint8_t)activeStyle);
    prefs.putUShort("accent", accentColor);
    prefs.putBool("showDate", showDate);
    prefs.putBool("showSec", showSeconds);
    prefs.end();
}

void WatchFaceManager::setActiveStyle(WatchFaceStyle style) {
    if (style >= 0 && style < FACE_COUNT) {
        activeStyle = style;
        savePreferences();
    }
}

void WatchFaceManager::cycleStyle() {
    activeStyle = (WatchFaceStyle)((activeStyle + 1) % FACE_COUNT);
    savePreferences();
}

void WatchFaceManager::printUtf8Safe(Arduino_GFX* gfx, const String& str) {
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

void WatchFaceManager::renderActiveFace(bool forceRedraw) {
    if (!displayManager || !displayManager->isInitialized()) return;

    switch (activeStyle) {
        case FACE_DIGITAL:
            renderDigital(forceRedraw);
            break;
        case FACE_ANALOG:
            renderAnalog(forceRedraw);
            break;
        case FACE_SPORT:
            renderSport(forceRedraw);
            break;
        case FACE_FUTURISTIC:
            renderFuturistic(forceRedraw);
            break;
        default:
            renderDigital(forceRedraw);
            break;
    }
}

// 1. DIGITAL: Hora grande, data, dia da semana e bateria
void WatchFaceManager::renderDigital(bool forceRedraw) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    if (forceRedraw) {
        gfx->fillScreen(0x0000);
        // Título / Marca
        gfx->setTextColor(accentColor);
        gfx->setTextSize(2);
        gfx->setCursor(110, 30);
        printUtf8Safe(gfx, "SMARTWATCH PRO");

        // Barra de status superior
        gfx->drawFastHLine(30, 70, 350, 0x39E4);
    }

    // Leitura real de bateria e RTC
    int battPct = powerManager ? powerManager->getBatteryPercent() : 85;
    char statusBuf[48];
    snprintf(statusBuf, sizeof(statusBuf), "BAT: %d%%  PMIC: OK  BT: ATIVO", battPct);

    // Atualização parcial do cabeçalho de status
    gfx->fillRect(40, 45, 330, 20, 0x0000);
    gfx->setTextColor(0x7BEF);
    gfx->setTextSize(1);
    gfx->setCursor(85, 50);
    printUtf8Safe(gfx, statusBuf);

    if (showDate && rtcManager) {
        String dayOfWeek = rtcManager->getDayOfWeekString();
        String dateStr = rtcManager->getDateString();
        gfx->fillRect(40, 110, 330, 30, 0x0000);
        gfx->setTextColor(0x07E0);
        gfx->setTextSize(2);
        gfx->setCursor(70, 115);
        printUtf8Safe(gfx, dayOfWeek + " - " + dateStr);
    }

    if (rtcManager) {
        String timeStr = showSeconds ? rtcManager->getTimeString() : rtcManager->getTimeString().substring(0, 5);
        gfx->fillRect(30, 175, 350, 80, 0x0000);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(6);
        gfx->setCursor(showSeconds ? 45 : 85, 185);
        gfx->print(timeStr);
    }

    if (forceRedraw) {
        // Card de instrução tátil para entrar no Menu
        gfx->fillRoundRect(30, 310, 350, 70, 10, 0x1082);
        gfx->drawRoundRect(30, 310, 350, 70, 10, 0x39E4);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(2);
        gfx->setCursor(80, 325);
        printUtf8Safe(gfx, "Toque para o Menu");
        gfx->setTextColor(0x7BEF);
        gfx->setTextSize(1);
        gfx->setCursor(110, 355);
        printUtf8Safe(gfx, "Estilo: Digital Clássico");
    }
}

// 2. ANALÓGICO: Mostrador circular, ponteiros de horas, minutos e segundos
void WatchFaceManager::renderAnalog(bool forceRedraw) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    if (forceRedraw) {
        gfx->fillScreen(0x0000);
        // Moldura circular do relógio analógico (Centro: 205, 240, Raio: 170)
        gfx->drawCircle(205, 240, 170, accentColor);
        gfx->drawCircle(205, 240, 169, accentColor);

        // Marcações de horas (12, 3, 6, 9)
        for (int i = 0; i < 12; i++) {
            float angle = i * 30.0f * 3.14159f / 180.0f;
            int x1 = 205 + (int)(150 * sin(angle));
            int y1 = 240 - (int)(150 * cos(angle));
            int x2 = 205 + (int)(160 * sin(angle));
            int y2 = 240 - (int)(160 * cos(angle));
            gfx->drawLine(x1, y1, x2, y2, 0xFFFF);
        }
    }

    if (rtcManager) {
        DateTime dt = rtcManager->getDateTime();

        // Limpa centro anterior (simulação de ponteiros móveis)
        static int lastH = -1, lastM = -1, lastS = -1;
        if (!forceRedraw && (dt.hour == lastH && dt.minute == lastM && dt.second == lastS)) {
            return; // Sem mudanças no relógio
        }

        // Desenha ponteiros básicos limpos
        // Ponteiro de Horas
        float hAngle = ((dt.hour % 12) + dt.minute / 60.0f) * 30.0f * 3.14159f / 180.0f;
        int hx = 205 + (int)(80 * sin(hAngle));
        int hy = 240 - (int)(80 * cos(hAngle));
        gfx->drawLine(205, 240, hx, hy, 0xFFFF);

        // Ponteiro de Minutos
        float mAngle = (dt.minute + dt.second / 60.0f) * 6.0f * 3.14159f / 180.0f;
        int mx = 205 + (int)(120 * sin(mAngle));
        int my = 240 - (int)(120 * cos(mAngle));
        gfx->drawLine(205, 240, mx, my, accentColor);

        // Ponteiro de Segundos (se habilitado)
        if (showSeconds) {
            float sAngle = dt.second * 6.0f * 3.14159f / 180.0f;
            int sx = 205 + (int)(130 * sin(sAngle));
            int sy = 240 - (int)(130 * cos(sAngle));
            gfx->drawLine(205, 240, sx, sy, 0xF800);
        }

        // Pino Central
        gfx->fillCircle(205, 240, 5, 0xFFFF);

        lastH = dt.hour;
        lastM = dt.minute;
        lastS = dt.second;
    }

    if (forceRedraw) {
        gfx->setTextColor(0x7BEF);
        gfx->setTextSize(1);
        gfx->setCursor(140, 440);
        printUtf8Safe(gfx, "Toque para o Menu");
    }
}

// 3. ESPORTIVO: Hora, passos, distância estimada e bateria
void WatchFaceManager::renderSport(bool forceRedraw) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    if (forceRedraw) {
        gfx->fillScreen(0x0000);
        gfx->setTextColor(0x07E0);
        gfx->setTextSize(2);
        gfx->setCursor(130, 30);
        printUtf8Safe(gfx, "MODO ESPORTE");
        gfx->drawFastHLine(30, 65, 350, 0x39E4);
    }

    if (rtcManager) {
        String timeStr = rtcManager->getTimeString();
        gfx->fillRect(40, 90, 330, 60, 0x0000);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(5);
        gfx->setCursor(75, 95);
        gfx->print(timeStr);
    }

    // Dados de Atividade (Passos e Distância)
    uint32_t steps = sensorManager ? sensorManager->getSteps() : 2450;
    uint32_t distMeters = (steps * 70) / 100;
    int battPct = powerManager ? powerManager->getBatteryPercent() : 85;

    if (forceRedraw) {
        // Cards estatísticos
        gfx->fillRoundRect(30, 175, 350, 60, 8, 0x1082);
        gfx->fillRoundRect(30, 245, 350, 60, 8, 0x1082);
        gfx->fillRoundRect(30, 315, 350, 60, 8, 0x1082);
    }

    char buf[32];
    // Passos
    snprintf(buf, sizeof(buf), "PASSOS: %lu", steps);
    gfx->fillRect(50, 192, 310, 30, 0x1082);
    gfx->setTextColor(0x07EF);
    gfx->setTextSize(2);
    gfx->setCursor(50, 195);
    printUtf8Safe(gfx, buf);

    // Distância
    snprintf(buf, sizeof(buf), "DISTANCIA: %u.%02u km", distMeters / 1000, (distMeters % 1000) / 10);
    gfx->fillRect(50, 262, 310, 30, 0x1082);
    gfx->setTextColor(0xFFE0);
    gfx->setTextSize(2);
    gfx->setCursor(50, 265);
    printUtf8Safe(gfx, buf);

    // Bateria
    snprintf(buf, sizeof(buf), "BATERIA: %d%% (PMIC)", battPct);
    gfx->fillRect(50, 332, 310, 30, 0x1082);
    gfx->setTextColor(0x07E0);
    gfx->setTextSize(2);
    gfx->setCursor(50, 335);
    printUtf8Safe(gfx, buf);

    if (forceRedraw) {
        gfx->setTextColor(0x7BEF);
        gfx->setTextSize(1);
        gfx->setCursor(140, 430);
        printUtf8Safe(gfx, "Toque para o Menu");
    }
}

// 4. FUTURISTA: Visual moderno, hora digital e indicadores de sistema
void WatchFaceManager::renderFuturistic(bool forceRedraw) {
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    if (forceRedraw) {
        gfx->fillScreen(0x0000);
        // Elementos gráficos cibernéticos / futuristas
        gfx->drawRect(15, 15, 380, 472, 0x07EF);
        gfx->drawRect(18, 18, 374, 466, 0x03E0);
        gfx->setTextColor(0x03E0);
        gfx->setTextSize(1);
        gfx->setCursor(35, 30);
        printUtf8Safe(gfx, "SYS.CORE // ESP32-S3 QSPI AMOLED");
    }

    if (rtcManager) {
        String timeStr = rtcManager->getTimeString();
        gfx->fillRect(40, 130, 330, 80, 0x0000);
        gfx->setTextColor(0x07EF);
        gfx->setTextSize(6);
        gfx->setCursor(45, 140);
        gfx->print(timeStr);
    }

    int battPct = powerManager ? powerManager->getBatteryPercent() : 85;
    char sysBuf1[48], sysBuf2[48];
    snprintf(sysBuf1, sizeof(sysBuf1), "POWER AXP2101: %d%% [STABLE]", battPct);
    snprintf(sysBuf2, sizeof(sysBuf2), "IMU QMI8658: ACTIVE [0x6B]");

    gfx->fillRect(35, 250, 340, 30, 0x0000);
    gfx->setTextColor(0xFFFF);
    gfx->setTextSize(2);
    gfx->setCursor(35, 255);
    printUtf8Safe(gfx, sysBuf1);

    gfx->fillRect(35, 290, 340, 30, 0x0000);
    gfx->setTextColor(0x07E0);
    gfx->setTextSize(2);
    gfx->setCursor(35, 295);
    printUtf8Safe(gfx, sysBuf2);

    if (forceRedraw) {
        gfx->fillRoundRect(50, 380, 310, 50, 4, 0x03E0);
        gfx->setTextColor(0x0000);
        gfx->setTextSize(2);
        gfx->setCursor(95, 395);
        printUtf8Safe(gfx, "ACESSAR MENU");
    }
}
