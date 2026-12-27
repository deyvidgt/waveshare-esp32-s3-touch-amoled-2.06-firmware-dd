#include "ClockApp.h"
#include <Arduino_GFX_Library.h>

ClockApp::ClockApp() : displayManager(nullptr), rtcManager(nullptr), lastTimeString(""), lastDateString(""), lastDayOfWeek("") {}

void ClockApp::init(DisplayManager* dispMgr, RTCManager* rtcMgr) {
    displayManager = dispMgr;
    rtcManager = rtcMgr;
    lastTimeString = "";
    lastDateString = "";
    lastDayOfWeek = "";
}

// Rotina ASCII simples, limpa e padronizada (sem acentos temporariamente, conforme solicitação)
static void printAsciiSafe(Arduino_GFX* gfx, const String& str) {
    for (size_t i = 0; i < str.length(); i++) {
        char c = str[i];
        // Ignora bytes UTF-8 estendidos / multibyte caso existam, imprimindo apenas ASCII puro
        if ((unsigned char)c < 128) {
            gfx->print(c);
        }
    }
}

void ClockApp::draw() {
    if (!displayManager || !displayManager->isInitialized() || !rtcManager) return;
    Arduino_GFX* gfx = displayManager->getGfx();
    if (!gfx) return;

    String timeStr = rtcManager->getTimeString();
    bool forceFullRedraw = (lastTimeString.length() == 0);

    if (forceFullRedraw) {
        // Desenho completo inicial (executado apenas uma vez)
        gfx->fillScreen(0x0000);

        // Título
        gfx->setTextColor(0x7BEF);
        gfx->setTextSize(2);
        gfx->setCursor(95, 20);
        gfx->print("SMARTWATCH PRO");

        gfx->drawFastHLine(40, 50, 330, 0x39E4);

        gfx->setTextColor(0x07EF);
        gfx->setTextSize(2);

        int startY = 65;
        int stepY = 22;

        // Textos padronizados em ASCII simples (sem acentos)
        gfx->setCursor(40, startY);
        printAsciiSafe(gfx, "Sabado");

        gfx->setCursor(40, startY + stepY * 1);
        printAsciiSafe(gfx, "Usuario");

        gfx->setCursor(40, startY + stepY * 2);
        printAsciiSafe(gfx, "Terca-feira");

        gfx->setCursor(40, startY + stepY * 3);
        printAsciiSafe(gfx, "Informacao");

        gfx->setCursor(40, startY + stepY * 4);
        printAsciiSafe(gfx, "Coracao");

        gfx->setCursor(40, startY + stepY * 5);
        printAsciiSafe(gfx, "Atencao");

        gfx->setCursor(40, startY + stepY * 6);
        printAsciiSafe(gfx, "Configuracoes");

        gfx->setCursor(40, startY + stepY * 7);
        printAsciiSafe(gfx, "Saude");

        gfx->setCursor(40, startY + stepY * 8.5);
        printAsciiSafe(gfx, "A E I O U A O C");

        // Bateria
        gfx->drawRect(135, 340, 140, 30, 0xFFFF);
        gfx->fillRect(265, 346, 6, 18, 0xFFFF);
        gfx->fillRect(141, 346, 115, 18, 0x07E0);

        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(1);
        gfx->setCursor(145, 380);
        printAsciiSafe(gfx, "Bateria: 85% (PMIC Ativo)");
    }

    // Atualização parcial do relógio (sem piscadas)
    if (forceFullRedraw || timeStr != lastTimeString) {
        gfx->fillRect(55, 400, 300, 45, 0x0000);
        gfx->setTextColor(0xFFFF);
        gfx->setTextSize(4);
        gfx->setCursor(55, 405);
        printAsciiSafe(gfx, timeStr);
        lastTimeString = timeStr;
    }
}

void ClockApp::updateIfNeeded() {
    if (!displayManager || !displayManager->isInitialized() || !rtcManager) return;
    draw();
}
