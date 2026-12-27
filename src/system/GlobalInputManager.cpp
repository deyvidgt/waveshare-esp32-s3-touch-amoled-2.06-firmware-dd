// src/system/GlobalInputManager.cpp
#include "GlobalInputManager.h"
#include "../hardware/AudioManager.h"
#include "../ui/Navigation.h"
#include "../ui/LockScreen.h"
#include "../ui/AlwaysOnDisplay.h"

int GlobalInputManager::_focusIndex = 0;
int GlobalInputManager::_focusMax = 5;

void GlobalInputManager::init() {
    ButtonManager::init();
    _focusIndex = 0;
    _focusMax = 5;
}

void GlobalInputManager::update() {
    ButtonManager::update();

    ButtonEvent pwrEv = ButtonManager::getEvent(ButtonID::PWR);
    if (pwrEv != ButtonEvent::NONE) {
        handlePowerButton(pwrEv);
    }

    ButtonEvent bootEv = ButtonManager::getEvent(ButtonID::BOOT);
    if (bootEv != ButtonEvent::NONE) {
        handleBootButton(bootEv);
    }
}

void GlobalInputManager::handlePowerButton(ButtonEvent ev) {
    if (ev == ButtonEvent::LONG_PRESS) {
        // PWR Longo: Abre menu de energia / controle central
        if (AlwaysOnDisplay::isActive()) {
            AlwaysOnDisplay::forceActive(false);
        }
        Navigation::push(ScreenID::CONTROL_CENTER);
        AudioManager::playEffect(SoundEffect::ALARM_CHIME);
    } else if (ev == ButtonEvent::SHORT_PRESS) {
        // PWR Curto: Acorda, desbloqueia ou volta
        if (AlwaysOnDisplay::isActive()) {
            AlwaysOnDisplay::forceActive(false);
            return;
        }
        if (LockScreen::isLocked()) {
            LockScreen::unlock();
            return;
        }
        if (Navigation::current() == ScreenID::WATCHFACE) {
            LockScreen::lock();
        } else {
            Navigation::pop();
        }
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

void GlobalInputManager::handleBootButton(ButtonEvent ev) {
    if (AlwaysOnDisplay::isActive()) {
        AlwaysOnDisplay::forceActive(false);
        return;
    }
    if (LockScreen::isLocked()) {
        return; // Ignora BOOT na tela bloqueada por segurança
    }

    if (ev == ButtonEvent::LONG_PRESS) {
        // BOOT Longo: Voltar
        Navigation::pop();
        AudioManager::playEffect(SoundEffect::UI_TICK);
    } else if (ev == ButtonEvent::SHORT_PRESS) {
        // BOOT Curto: Confirmar ou ciclar foco/seleção sem touch
        _focusIndex = (_focusIndex + 1) % _focusMax;
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

int GlobalInputManager::getFocusedIndex() {
    return _focusIndex;
}

void GlobalInputManager::setFocusMax(int maxItems) {
    _focusMax = max(1, maxItems);
    if (_focusIndex >= _focusMax) _focusIndex = _focusMax - 1;
}

void GlobalInputManager::resetFocus() {
    _focusIndex = 0;
}
