// src/apps/FlashlightApp.cpp
#include "FlashlightApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX FlashlightApp::_gfx;
uint8_t FlashlightApp::_level = 3;

void FlashlightApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _level = 3;
}

void FlashlightApp::toggleBrightness() {
    _level = (_level % 3) + 1;
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

uint8_t FlashlightApp::getBrightness() {
    return _level;
}

void FlashlightApp::onTap(int16_t x, int16_t y) {
    (void)x; (void)y;
    toggleBrightness();
}

void FlashlightApp::draw() {
    uint16_t col = 0x0000;
    if (_level == 1) col = 0x8410;      // Cinza claro / Baixo brilho
    if (_level == 2) col = 0xCE79;      // Branco moderado
    if (_level == 3) col = 0xFFFF;      // Branco puro máximo

    if (_gfx.fillRect) {
        _gfx.fillRect(0, 0, _gfx.width, _gfx.height, col);
    }
}
