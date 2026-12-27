// src/ui/AlwaysOnDisplay.cpp
#include "AlwaysOnDisplay.h"
#include "ThemeManager.h"
#include "WatchFaces.h"
#include "../hardware/AudioManager.h"
#include <math.h>

CanvasGFX AlwaysOnDisplay::_gfx;
AodConfig AlwaysOnDisplay::_config;
Preferences AlwaysOnDisplay::_prefs;
bool AlwaysOnDisplay::_active = false;
uint32_t AlwaysOnDisplay::_lastActivityMs = 0;
uint32_t AlwaysOnDisplay::_lastPixelShiftMs = 0;
int AlwaysOnDisplay::_shiftX = 0;
int AlwaysOnDisplay::_shiftY = 0;

void AlwaysOnDisplay::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("aod_settings", false);
    _config.enabled = _prefs.getBool("enabled", true);
    _config.brightness = _prefs.getUChar("bright", 15);
    _config.timeoutSeconds = _prefs.getUInt("timeout", 15);
    _config.nightMode = _prefs.getBool("night", false);
    _config.startNightHour = _prefs.getUChar("startH", 22);
    _config.endNightHour = _prefs.getUChar("endH", 6);
    _active = false;
    _lastActivityMs = millis();
    _lastPixelShiftMs = millis();
    _shiftX = 0;
    _shiftY = 0;
}

void AlwaysOnDisplay::forceActive(bool active) {
    _active = active;
    if (!active) {
        _lastActivityMs = millis();
    }
}

bool AlwaysOnDisplay::isActive() {
    return _active;
}

const AodConfig& AlwaysOnDisplay::getConfig() {
    return _config;
}

void AlwaysOnDisplay::saveConfig(const AodConfig& config) {
    _config = config;
    _prefs.putBool("enabled", _config.enabled);
    _prefs.putUChar("bright", _config.brightness);
    _prefs.putUInt("timeout", _config.timeoutSeconds);
    _prefs.putBool("night", _config.nightMode);
    _prefs.putUChar("startH", _config.startNightHour);
    _prefs.putUChar("endH", _config.endNightHour);
}

void AlwaysOnDisplay::applyPixelShift(int& x, int& y) {
    x += _shiftX;
    y += _shiftY;
}

void AlwaysOnDisplay::update(bool isTouched, bool isMoving) {
    uint32_t now = millis();

    if (isTouched || isMoving) {
        _lastActivityMs = now;
        if (_active) {
            _active = false;
            AudioManager::playEffect(SoundEffect::UI_TICK);
        }
        return;
    }

    if (!_config.enabled) {
        _active = false;
        return;
    }

    // Verifica inatividade para entrar no AOD
    if (!_active && (now - _lastActivityMs >= (_config.timeoutSeconds * 1000UL))) {
        _active = true;
    }

    // Proteção de tela contra burn-in (Pixel Shifting a cada 60 segundos)
    if (_active && (now - _lastPixelShiftMs >= 60000UL)) {
        _lastPixelShiftMs = now;
        _shiftX = (int)(random(0, 5) - 2); // Deslocamento entre -2 e +2 px
        _shiftY = (int)(random(0, 5) - 2);
    }
}

void AlwaysOnDisplay::draw(const WatchTelemetry& telemetry) {
    if (!_active) return;

    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) {
        _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000); // Fundo preto puro para AMOLED
    }

    int cx = 205 + _shiftX;
    int cy = 251 + _shiftY;

    // Hora em destaque discreta (baixo consumo / áreas brancas mínimas)
    char timeBuf[8];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", telemetry.hour, telemetry.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(cx, cy - 30, timeBuf, p.textSecondary, 5);
    }

    // Data e bateria discretas
    char subBuf[32];
    snprintf(subBuf, sizeof(subBuf), "%02d/%02d  BAT %d%%", telemetry.day, telemetry.month, telemetry.batteryPct);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(cx, cy + 45, subBuf, 0x4208, 1); // Cinza escuro para economizar energia e proteger o AMOLED
    }
}
