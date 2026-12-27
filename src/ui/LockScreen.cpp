// src/ui/LockScreen.cpp
#include "LockScreen.h"
#include "ThemeManager.h"
#include "WatchFaces.h"
#include "../hardware/AudioManager.h"
#include "../apps/WelcomeSetupApp.h"
#include "../connectivity/NotificationCenter.h"

CanvasGFX LockScreen::_gfx;
bool LockScreen::_locked = false;
uint32_t LockScreen::_lastActivityMs = 0;
float LockScreen::_dragOffset = 0.0f;
LockSettings LockScreen::_settings;
Preferences LockScreen::_prefs;

void LockScreen::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("lock_settings", false);
    _settings.autoLockEnabled = _prefs.getBool("autoLock", true);
    _settings.timeoutSeconds = _prefs.getUInt("timeout", 30);
    _settings.showNotifications = _prefs.getBool("showNotif", false);
    _settings.showUserName = _prefs.getBool("showName", true);
    _lastActivityMs = millis();
    _locked = false;
    _dragOffset = 0.0f;
}

void LockScreen::lock() {
    _locked = true;
    _dragOffset = 0.0f;
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void LockScreen::unlock() {
    _locked = false;
    _dragOffset = 0.0f;
    _lastActivityMs = millis();
    AudioManager::playEffect(SoundEffect::SUCCESS);
}

bool LockScreen::isLocked() {
    return _locked;
}

void LockScreen::setLocked(bool locked) {
    if (locked) lock();
    else unlock();
}

void LockScreen::updateActivity() {
    _lastActivityMs = millis();
}

void LockScreen::checkAutoLock(uint32_t activeMinutesOrMs) {
    (void)activeMinutesOrMs;
    if (!_settings.autoLockEnabled || _locked) return;
    if (millis() - _lastActivityMs > (_settings.timeoutSeconds * 1000UL)) {
        lock();
    }
}

void LockScreen::onTouchDrag(int16_t dx, int16_t dy) {
    if (!_locked) return;
    // Deslize vertical para desbloquear (puxar para cima)
    _dragOffset += dy;
    _dragOffset = constrain(_dragOffset, -300.0f, 0.0f);
}

void LockScreen::onTouchUp() {
    if (!_locked) return;
    if (_dragOffset < -110.0f) {
        unlock();
    } else {
        _dragOffset = 0.0f; // Cancela se não completar o gesto
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

const LockSettings& LockScreen::getSettings() {
    return _settings;
}

void LockScreen::saveSettings(const LockSettings& settings) {
    _settings = settings;
    _prefs.putBool("autoLock", _settings.autoLockEnabled);
    _prefs.putUInt("timeout", _settings.timeoutSeconds);
    _prefs.putBool("showNotif", _settings.showNotifications);
    _prefs.putBool("showName", _settings.showUserName);
}

void LockScreen::draw(const WatchTelemetry& telemetry) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) {
        _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000); // Preto AMOLED puro
    }

    // Hora em destaque
    char timeBuf[8];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", telemetry.hour, telemetry.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 150 + (int)_dragOffset, timeBuf, p.textPrimary, 6);
    }

    // Data e dia da semana
    char dateBuf[32];
    snprintf(dateBuf, sizeof(dateBuf), "%s, %02d/%02d", telemetry.weekday, telemetry.day, telemetry.month);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 230 + (int)_dragOffset, dateBuf, p.accentSecondary, 2);
    }

    // Indicadores discretos (Bateria e BLE)
    char indBuf[32];
    snprintf(indBuf, sizeof(indBuf), "BAT %d%%  %s", telemetry.batteryPct, telemetry.bleConnected ? "BLE" : "");
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 290 + (int)_dragOffset, indBuf, p.textSecondary, 1);
    }

    // Nome do usuário discreto
    if (_settings.showUserName && WelcomeSetupApp::isCompleted()) {
        String uname = WelcomeSetupApp::getUserName();
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 330 + (int)_dragOffset, uname.c_str(), p.accentPrimary, 1);
        }
    }

    // Notificações resumidas na tela de bloqueio (se ativado)
    if (_settings.showNotifications && NotificationCenter::unreadCount() > 0) {
        char notifBadge[32];
        snprintf(notifBadge, sizeof(notifBadge), "%d nova(s) notificacao(oes)", NotificationCenter::unreadCount());
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 370 + (int)_dragOffset, notifBadge, p.warning, 1);
        }
    }

    // Texto de instrução para desbloquear
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 440 + (int)_dragOffset, "^ Deslize para cima para desbloquear", p.textSecondary, 1);
    }
}
