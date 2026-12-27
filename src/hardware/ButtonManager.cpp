// src/hardware/ButtonManager.cpp
#include "ButtonManager.h"
#include "../config/PinConfig.h"

uint32_t ButtonManager::_pwrDownMs = 0;
uint32_t ButtonManager::_bootDownMs = 0;
bool ButtonManager::_pwrStateLast = HIGH;
bool ButtonManager::_bootStateLast = HIGH;
ButtonEvent ButtonManager::_pwrEvent = ButtonEvent::NONE;
ButtonEvent ButtonManager::_bootEvent = ButtonEvent::NONE;
bool ButtonManager::_pwrLongFired = false;
bool ButtonManager::_bootLongFired = false;
bool ButtonManager::_bootPinBootstrapped = false;

void ButtonManager::init() {
    // Configura apenas o PWR como entrada pullup. O GPIO0 (BOOT) é preservado sem interferir
    // no bootstrap original e modo de gravação (download mode) do ESP32-S3.
    pinMode(PWR_BTN_PIN, INPUT_PULLUP);
    pinMode(BOOT_BTN_PIN, INPUT_PULLUP);

    _pwrStateLast = digitalRead(PWR_BTN_PIN);
    _bootStateLast = digitalRead(BOOT_BTN_PIN);
    _pwrEvent = ButtonEvent::NONE;
    _bootEvent = ButtonEvent::NONE;
    _bootPinBootstrapped = (millis() > 3000); // Garante estabilização pós-boot
}

void ButtonManager::update() {
    uint32_t now = millis();

    // Se o sistema estiver nos primeiros instantes de boot, ignora o GPIO0 para permitir flashing
    if (!_bootPinBootstrapped && now > 3000) {
        _bootPinBootstrapped = true;
    }

    // Reset de eventos passados
    _pwrEvent = ButtonEvent::NONE;
    _bootEvent = ButtonEvent::NONE;

    // --- Tratamento Botão PWR (GPIO 10) ---
    bool pwrRaw = digitalRead(PWR_BTN_PIN);
    if (pwrRaw == LOW && _pwrStateLast == HIGH) {
        _pwrDownMs = now;
        _pwrLongFired = false;
    } else if (pwrRaw == LOW && _pwrStateLast == LOW) {
        if (!_pwrLongFired && (now - _pwrDownMs >= 1200)) {
            _pwrEvent = ButtonEvent::LONG_PRESS;
            _pwrLongFired = true;
        }
    } else if (pwrRaw == HIGH && _pwrStateLast == LOW) {
        if (!_pwrLongFired && (now - _pwrDownMs >= 30)) {
            _pwrEvent = ButtonEvent::SHORT_PRESS;
        }
    }
    _pwrStateLast = pwrRaw;

    // --- Tratamento Botão BOOT (GPIO 0) com Proteção de Bootstrap ---
    if (_bootPinBootstrapped) {
        bool bootRaw = digitalRead(BOOT_BTN_PIN);
        if (bootRaw == LOW && _bootStateLast == HIGH) {
            _bootDownMs = now;
            _bootLongFired = false;
        } else if (bootRaw == LOW && _bootStateLast == LOW) {
            if (!_bootLongFired && (now - _bootDownMs >= 1000)) {
                _bootEvent = ButtonEvent::LONG_PRESS;
                _bootLongFired = true;
            }
        } else if (bootRaw == HIGH && _bootStateLast == LOW) {
            if (!_bootLongFired && (now - _bootDownMs >= 30)) {
                _bootEvent = ButtonEvent::SHORT_PRESS;
            }
        }
        _bootStateLast = bootRaw;
    }
}

ButtonEvent ButtonManager::getEvent(ButtonID btn) {
    if (btn == ButtonID::PWR) {
        ButtonEvent ev = _pwrEvent;
        _pwrEvent = ButtonEvent::NONE;
        return ev;
    } else {
        ButtonEvent ev = _bootEvent;
        _bootEvent = ButtonEvent::NONE;
        return ev;
    }
}

bool ButtonManager::isPressed(ButtonID btn) {
    if (btn == ButtonID::PWR) return digitalRead(PWR_BTN_PIN) == LOW;
    if (!_bootPinBootstrapped) return false;
    return digitalRead(BOOT_BTN_PIN) == LOW;
}
