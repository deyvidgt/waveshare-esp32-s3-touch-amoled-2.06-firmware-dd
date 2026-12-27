// src/apps/WelcomeSetupApp.cpp
#include "WelcomeSetupApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <stdio.h>
#include <string.h>

CanvasGFX WelcomeSetupApp::_gfx;
Preferences WelcomeSetupApp::_prefs;
char WelcomeSetupApp::_nameBuffer[24] = "";
bool WelcomeSetupApp::_completed = false;

void WelcomeSetupApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("user_profile", false);
    _completed = _prefs.getBool("setup_done", false);
    String savedName = _prefs.getString("username", "");
    strlcpy(_nameBuffer, savedName.c_str(), sizeof(_nameBuffer));
}

bool WelcomeSetupApp::isCompleted() {
    return _completed;
}

void WelcomeSetupApp::setCompleted(bool completed) {
    _completed = completed;
    _prefs.putBool("setup_done", completed);
}

String WelcomeSetupApp::getUserName() {
    return String(_nameBuffer);
}

void WelcomeSetupApp::setUserName(const char* name) {
    if (!name || !*name) return;
    strlcpy(_nameBuffer, name, sizeof(_nameBuffer));
    _prefs.putString("username", _nameBuffer);
    setCompleted(true);
    AudioManager::playEffect(SoundEffect::SUCCESS);
}

void WelcomeSetupApp::pressKey(char key) {
    AudioManager::playEffect(SoundEffect::UI_TICK);
    size_t len = strlen(_nameBuffer);
    if (len < 20) {
        _nameBuffer[len] = key;
        _nameBuffer[len + 1] = '\0';
    }
}

void WelcomeSetupApp::backspace() {
    AudioManager::playEffect(SoundEffect::UI_TICK);
    size_t len = strlen(_nameBuffer);
    if (len > 0) {
        _nameBuffer[len - 1] = '\0';
    }
}

void WelcomeSetupApp::onTap(int16_t x, int16_t y) {
    // Botão CONTINUAR no rodapé (se houver nome preenchido)
    if (y >= 430 && x >= 40 && x <= 370) {
        if (strlen(_nameBuffer) > 0) {
            setUserName(_nameBuffer);
        } else {
            AudioManager::playTone(180, 250); // Erro: nome vazio
        }
        return;
    }

    // Teclado virtual simplificado (linhas na parte inferior)
    if (y >= 220 && y <= 415) {
        // Tecla Backspace na última linha à direita
        if (y >= 355 && x >= 310) {
            backspace();
            return;
        }

        // Simulação de clique de letras/espaço no teclado virtual em grade
        const char* rowChars[3] = { "ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ " };
        int row = (y - 220) / 45;
        if (row >= 0 && row < 3) {
            int col = x / 41;
            int maxCol = strlen(rowChars[row]);
            if (col >= 0 && col < maxCol) {
                char c = rowChars[row][col];
                pressKey(c);
            }
        }
    }
}

void WelcomeSetupApp::drawKeyboard() {
    const auto& p = ThemeManager::getPalette();
    const char* rows[3] = { "ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ " };

    for (int r = 0; r < 3; r++) {
        int len = strlen(rows[r]);
        for (int c = 0; c < len; c++) {
            int bx = 10 + c * 40;
            int by = 220 + r * 44;
            if (_gfx.fillRoundRect) {
                _gfx.fillRoundRect(bx, by, 36, 40, 8, p.bgCard);
            }
            char str[2] = { rows[r][c], '\0' };
            if (_gfx.drawTextCentered) {
                _gfx.drawTextCentered(bx + 18, by + 12, str, p.textPrimary, 2);
            }
        }
    }

    // Botão Apagar (BS)
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(310, 352, 90, 40, 8, p.bgElevated);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(355, 364, "APAGAR", p.textPrimary, 1);
    }
}

void WelcomeSetupApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 35, "BEM-VINDO AO SMARTWATCH PRO", p.accentPrimary, 2);
        _gfx.drawTextCentered(205, 75, "Como podemos chamar voce?", p.textSecondary, 1);
    }

    // Campo de texto do nome
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(30, 110, 350, 64, 16, p.bgCard);
    }
    char displayStr[28];
    snprintf(displayStr, sizeof(displayStr), "%s_", _nameBuffer);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 134, displayStr, p.textPrimary, 3);
    }

    // Desenhar teclado virtual
    drawKeyboard();

    // Botão Continuar
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(40, 430, 330, 56, 18, (strlen(_nameBuffer) > 0) ? p.accentPrimary : p.bgCard);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 450, "CONTINUAR", (strlen(_nameBuffer) > 0) ? 0x0000 : p.textSecondary, 2);
    }
}
