// src/apps/GpioControllerApp.cpp
#include "GpioControllerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>

CanvasGFX GpioControllerApp::_gfx;
bool GpioControllerApp::_pinStates[4] = {false, false, false, false};

void GpioControllerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
}

void GpioControllerApp::togglePin(int idx) {
    _pinStates[idx] = !_pinStates[idx];
    const int pins[] = { 1, 2, 3, 4 }; // Pinos de exemplo GPIO livres no ESP32-S3
    pinMode(pins[idx], OUTPUT);
    digitalWrite(pins[idx], _pinStates[idx] ? HIGH : LOW);

    AudioManager::playEffect(SoundEffect::UI_TICK);
    VibrationManager::pulse(80);
}

void GpioControllerApp::onTap(int16_t x, int16_t y) {
    if (y < 90) return;
    int row = (y - 90) / 95;
    if (row >= 0 && row < 4) {
        togglePin(row);
    }
}

void GpioControllerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "CONTROLE GPIO", p.accentSecondary, 2);
    }

    const char* pinLabels[] = { "GPIO 1 (Expansao)", "GPIO 2 (Expansao)", "GPIO 3 (Expansao)", "GPIO 4 (Expansao)" };

    for (int i = 0; i < 4; i++) {
        int y = 90 + i * 95;
        uint16_t col = _pinStates[i] ? p.success : p.bgCard;

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(20, y, 370, 80, 16, col);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, y + 40, pinLabels[i], _pinStates[i] ? 0x0000 : p.textPrimary, 2);
        }
    }
}
