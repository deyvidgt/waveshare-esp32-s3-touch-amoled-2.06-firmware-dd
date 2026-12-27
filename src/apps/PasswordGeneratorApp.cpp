// src/apps/PasswordGeneratorApp.cpp
#include "PasswordGeneratorApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <stdlib.h>

CanvasGFX PasswordGeneratorApp::_gfx;
char PasswordGeneratorApp::_password[32] = "Ab3#9Xk2!";
bool PasswordGeneratorApp::_useUpper = true;
bool PasswordGeneratorApp::_useNumbers = true;
bool PasswordGeneratorApp::_useSymbols = true;
uint8_t PasswordGeneratorApp::_length = 10;

void PasswordGeneratorApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    generate();
}

void PasswordGeneratorApp::generate() {
    const char lower[] = "abcdefghijklmnopqrstuvwxyz";
    const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char nums[] = "0123456789";
    const char syms[] = "!@#$%^&*()_+-=[]{}";

    char pool[128];
    strcpy(pool, lower);
    if (_useUpper) strcat(pool, upper);
    if (_useNumbers) strcat(pool, nums);
    if (_useSymbols) strcat(pool, syms);

    int poolLen = strlen(pool);
    if (poolLen == 0) {
        strcpy(_password, "Selecione algo");
        return;
    }

    for (int i = 0; i < _length && i < 30; i++) {
        int idx = rand() % poolLen;
        _password[i] = pool[idx];
    }
    _password[_length < 30 ? _length : 30] = '\0';
    AudioManager::playEffect(SoundEffect::SUCCESS);
}

void PasswordGeneratorApp::toggleUpper() {
    _useUpper = !_useUpper;
    generate();
}

void PasswordGeneratorApp::toggleNumbers() {
    _useNumbers = !_useNumbers;
    generate();
}

void PasswordGeneratorApp::toggleSymbols() {
    _useSymbols = !_useSymbols;
    generate();
}

const char* PasswordGeneratorApp::getPassword() {
    return _password;
}

void PasswordGeneratorApp::onTap(int16_t x, int16_t y) {
    // Botão de Gerar Novo
    if (y >= 350 && y <= 420) {
        generate();
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
    // Toggles de opções
    else if (y >= 180 && y <= 230) {
        toggleUpper();
    }
    else if (y >= 240 && y <= 290) {
        toggleNumbers();
    }
    else if (y >= 300 && y <= 350) {
        toggleSymbols();
    }
}

void PasswordGeneratorApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "GERADOR DE SENHAS", p.accentPrimary, 2);
    }

    // Caixa da senha gerada
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 70, 362, 80, 16, p.bgCard);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 105, _password, p.textPrimary, 3);
    }

    // Opções (Maiúsculas, Números, Símbolos)
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 180, 362, 45, 12, _useUpper ? p.accentPrimary : p.bgCard);
        _gfx.fillRoundRect(24, 235, 362, 45, 12, _useNumbers ? p.accentPrimary : p.bgCard);
        _gfx.fillRoundRect(24, 290, 362, 45, 12, _useSymbols ? p.accentPrimary : p.bgCard);
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 200, _useUpper ? "MAIÚSCULAS: ATIVADO" : "MAIÚSCULAS: DESATIVADO", 0x0000, 1);
        _gfx.drawTextCentered(205, 255, _useNumbers ? "NÚMEROS: ATIVADO" : "NÚMEROS: DESATIVADO", 0x0000, 1);
        _gfx.drawTextCentered(205, 310, _useSymbols ? "SÍMBOLOS: ATIVADO" : "SÍMBOLOS: DESATIVADO", 0x0000, 1);
    }

    // Botão Gerar
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 360, 362, 60, 18, p.success);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 385, "GERAR NOVA SENHA", 0x0000, 2);
    }
}
