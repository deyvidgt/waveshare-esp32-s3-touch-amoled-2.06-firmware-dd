// src/apps/SosApp.cpp
#include "SosApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <WiFi.h>
#include <string.h>

CanvasGFX SosApp::_gfx;
EmergencyContact SosApp::_contacts[3];
Preferences SosApp::_prefs;
bool SosApp::_countingDown = false;
bool SosApp::_triggered = false;
uint32_t SosApp::_countdownStartMs = 0;
int SosApp::_countdownSeconds = 5;
char SosApp::_lastResult[64] = "Pronto para acionamento de emergencia";

void SosApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    loadContacts();
    _countingDown = false;
    _triggered = false;
}

void SosApp::loadContacts() {
    _prefs.begin("sos_contacts", false);
    for (int i = 0; i < 3; i++) {
        char keyN[16], keyP[16], keyA[16];
        snprintf(keyN, sizeof(keyN), "name%d", i);
        snprintf(keyP, sizeof(keyP), "phone%d", i);
        snprintf(keyA, sizeof(keyA), "active%d", i);

        String n = _prefs.getString(keyN, i == 0 ? "Contato SOS" : "");
        String p = _prefs.getString(keyP, i == 0 ? "190" : "");
        bool a = _prefs.getBool(keyA, i == 0);

        strlcpy(_contacts[i].name, n.c_str(), sizeof(_contacts[i].name));
        strlcpy(_contacts[i].phone, p.c_str(), sizeof(_contacts[i].phone));
        _contacts[i].active = a;
    }
}

void SosApp::saveContacts() {
    for (int i = 0; i < 3; i++) {
        char keyN[16], keyP[16], keyA[16];
        snprintf(keyN, sizeof(keyN), "name%d", i);
        snprintf(keyP, sizeof(keyP), "phone%d", i);
        snprintf(keyA, sizeof(keyA), "active%d", i);

        _prefs.putString(keyN, _contacts[i].name);
        _prefs.putString(keyP, _contacts[i].phone);
        _prefs.putBool(keyA, _contacts[i].active);
    }
}

void SosApp::setContact(int index, const char* name, const char* phone) {
    if (index < 0 || index >= 3) return;
    strlcpy(_contacts[index].name, name ? name : "", sizeof(_contacts[index].name));
    strlcpy(_contacts[index].phone, phone ? phone : "", sizeof(_contacts[index].phone));
    _contacts[index].active = (strlen(_contacts[index].name) > 0);
    saveContacts();
}

const EmergencyContact* SosApp::getContact(int index) {
    if (index < 0 || index >= 3) return nullptr;
    return &_contacts[index];
}

void SosApp::startCountdown() {
    if (_countingDown || _triggered) return;
    _countingDown = true;
    _countdownStartMs = millis();
    _countdownSeconds = 5;
    strlcpy(_lastResult, "Contagem regressiva iniciada...", sizeof(_lastResult));
    AudioManager::playEffect(SoundEffect::ALARM_CHIME);
}

void SosApp::cancelCountdown() {
    if (!_countingDown) return;
    _countingDown = false;
    strlcpy(_lastResult, "Acionamento SOS cancelado pelo usuario.", sizeof(_lastResult));
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void SosApp::triggerSos() {
    _countingDown = false;
    _triggered = true;
    // Nao existe canal de envio implementado (BLEManager nao tem funcao de envio e nao ha
    // transmissao Wi-Fi para emergencia). Portanto o SOS NAO e transmitido: so o alarme local toca.
    strlcpy(_lastResult, "SOS NAO transmitido: envio ao celular nao implementado. Ligue 190 ou 192.", sizeof(_lastResult));
    AudioManager::playTone(180, 500);
}

bool SosApp::isCountingDown() { return _countingDown; }
bool SosApp::isTriggered() { return _triggered; }

void SosApp::update() {
    if (!_countingDown) return;
    uint32_t elapsed = (millis() - _countdownStartMs) / 1000;
    if (elapsed >= 5) {
        triggerSos();
    } else {
        _countdownSeconds = 5 - (int)elapsed;
    }
}

void SosApp::onTap(int16_t x, int16_t y) {
    // Botão Grande SOS / Cancelar
    if (y >= 150 && y <= 330) {
        if (_countingDown) {
            cancelCountdown();
        } else {
            startCountdown();
        }
        return;
    }
    // Botão Resetar estado após disparo
    if (_triggered && y >= 370 && y <= 450) {
        _triggered = false;
        strlcpy(_lastResult, "Pronto para acionamento de emergencia", sizeof(_lastResult));
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

void SosApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "SISTEMA DE EMERGENCIA SOS", p.danger, 2);
    }

    // Status de Conectividade
    char connBuf[48];
    bool wifi = (WiFi.status() == WL_CONNECTED);
    snprintf(connBuf, sizeof(connBuf), "WiFi: %s  |  BLE: nao implementado", wifi ? "Conectado" : "Desconectado");
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 62, connBuf, p.textSecondary, 1);
    }

    // Botão Central SOS ou Contagem Regressiva
    uint16_t btnCol = _countingDown ? p.warning : (_triggered ? p.warning : p.danger);
    if (_gfx.fillCircle) {
        _gfx.fillCircle(205, 240, 95, btnCol);
        _gfx.drawCircle(205, 240, 102, p.textPrimary);
    }

    if (_gfx.drawTextCentered) {
        if (_countingDown) {
            char secStr[8];
            snprintf(secStr, sizeof(secStr), "%d", _countdownSeconds);
            _gfx.drawTextCentered(205, 212, "CANCELAR", 0x0000, 2);
            _gfx.drawTextCentered(205, 248, secStr, 0x0000, 4);
        } else if (_triggered) {
            _gfx.drawTextCentered(205, 230, "ALARME", 0x0000, 3);
        } else {
            _gfx.drawTextCentered(205, 230, "SOS", 0x0000, 5);
        }
    }

    // Contatos principais cadastrados
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 355, 362, 54, 14, p.bgCard);
    }
    char contactInfo[64];
    snprintf(contactInfo, sizeof(contactInfo), "Contato: %s (%s)", _contacts[0].name, _contacts[0].phone);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 376, contactInfo, p.textPrimary, 2);
        _gfx.drawTextCentered(205, 432, _lastResult, p.warning, 1);
    }
}
