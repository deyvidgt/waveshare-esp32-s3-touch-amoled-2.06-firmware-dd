// src/apps/SpecAnalyzerApp.cpp
#include "SpecAnalyzerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX SpecAnalyzerApp::_gfx;
uint8_t SpecAnalyzerApp::_bars[16] = {0};

void SpecAnalyzerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    for (int i = 0; i < 16; i++) _bars[i] = 0;
}

void SpecAnalyzerApp::onTap(int16_t x, int16_t y) {
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void SpecAnalyzerApp::update() {
    // Captura de audio nao implementada: nenhuma barra recebe valor falso.
}

void SpecAnalyzerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 30, "ANALISADOR DE ESPECTRO", p.accentPrimary, 2);
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 90, "Captura de audio nao implementada", p.warning, 1);
    }

    int barWidth = 20;
    int spacing = 4;
    int startX = (410 - (16 * (barWidth + spacing))) / 2;

    for (int i = 0; i < 16; i++) {
        int h = (_bars[i] * 300) / 100;
        int x = startX + i * (barWidth + spacing);
        int y = 420 - h;
        if (_gfx.fillRect) {
            _gfx.fillRect(x, y, barWidth, h, p.accentSecondary);
        }
    }
}
