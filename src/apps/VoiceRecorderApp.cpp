// src/apps/VoiceRecorderApp.cpp
#include "VoiceRecorderApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>

CanvasGFX VoiceRecorderApp::_gfx;
bool VoiceRecorderApp::_recording = false;
bool VoiceRecorderApp::_playing = false;
uint32_t VoiceRecorderApp::_durationMs = 0;
uint32_t VoiceRecorderApp::_startMs = 0;

void VoiceRecorderApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _recording = false;
    _playing = false;
    _durationMs = 0;
}

void VoiceRecorderApp::toggleRecord() {
    if (_recording) {
        _recording = false;
        _durationMs = millis() - _startMs;
        AudioManager::playEffect(SoundEffect::SUCCESS);
        VibrationManager::pulse(200);
    } else {
        _playing = false;
        _recording = true;
        _startMs = millis();
        AudioManager::playEffect(SoundEffect::UI_TICK);
        VibrationManager::pulse(100);
    }
}

void VoiceRecorderApp::playRecord() {
    if (_durationMs == 0 || _recording) return;
    _playing = !_playing;
    AudioManager::playEffect(SoundEffect::NOTIFICATION);
    VibrationManager::pulse(150);
}

void VoiceRecorderApp::onTap(int16_t x, int16_t y) {
    // Botão Gravar / Parar
    if (y >= 240 && y <= 330) {
        toggleRecord();
    }
    // Botão Reproduzir
    else if (y >= 350 && y <= 440 && _durationMs > 0 && !_recording) {
        playRecord();
    }
}

void VoiceRecorderApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "GRAVADOR DE VOZ", p.accentSecondary, 2);
    }

    // Painel de Status / Onda Sonora Simulada
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 70, 370, 140, 20, p.bgCard);
    }

    char timeStr[32];
    uint32_t curDur = _recording ? (millis() - _startMs) : _durationMs;
    snprintf(timeStr, sizeof(timeStr), "%02lu:%02lu.%lu", (curDur / 60000) % 60, (curDur / 1000) % 60, (curDur / 100) % 10);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 110, _recording ? "GRAVANDO..." : (_playing ? "REPRODUZINDO..." : "PRONTO"), _recording ? p.warning : p.success, 2);
        _gfx.drawTextCentered(205, 160, timeStr, p.textPrimary, 4);
    }

    // Botão Gravar (Vermelho se gravando, Verde se parado)
    uint16_t recCol = _recording ? p.warning : p.accentPrimary;
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 240, 370, 80, 20, recCol);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 280, _recording ? "PARAR GRAVAÇÃO" : "INICIAR GRAVAÇÃO", 0x0000, 2);
    }

    // Botão Reproduzir
    if (_durationMs > 0 && !_recording) {
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(20, 350, 370, 80, 20, p.bgElevated);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 390, _playing ? "PAUSAR REPRODUÇÃO" : "OUVIR GRAVAÇÃO", p.textPrimary, 2);
        }
    }
}
