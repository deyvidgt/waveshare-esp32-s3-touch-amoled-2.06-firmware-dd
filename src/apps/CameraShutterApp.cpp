// src/apps/CameraShutterApp.cpp
#include "CameraShutterApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>

CanvasGFX CameraShutterApp::_gfx;
bool CameraShutterApp::_shotTaken = false;
uint32_t CameraShutterApp::_shotTimer = 0;

void CameraShutterApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _shotTaken = false;
}

void CameraShutterApp::triggerShot() {
    _shotTaken = true;
    _shotTimer = millis();
    AudioManager::playEffect(SoundEffect::SUCCESS);
    VibrationManager::pulse(300);
}

void CameraShutterApp::onTap(int16_t x, int16_t y) {
    // Disparador principal (botão grande)
    if (y >= 260) {
        triggerShot();
    }
}

void CameraShutterApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "CAMERA SHUTTER", p.accentSecondary, 2);
    }

    // Visor da Câmera (Simulado / Viewfinder)
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 70, 370, 170, 20, p.bgCard);
    }

    if (_shotTaken && (millis() - _shotTimer < 800)) {
        // Efeito de flash na tela
        if (_gfx.fillRect) _gfx.fillRect(20, 70, 370, 170, 0xFFFF);
    } else {
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 155, "Pronto para foto (BLE)", p.textPrimary, 2);
        }
    }

    // Botão Disparador
    if (_gfx.fillCircle) {
        _gfx.fillCircle(205, 360, 65, p.accentPrimary);
        _gfx.fillCircle(205, 360, 50, p.bgPrimary);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 352, "FOTO", p.textPrimary, 2);
    }
}
