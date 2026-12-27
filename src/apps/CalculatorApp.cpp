// src/apps/CalculatorApp.cpp
#include "CalculatorApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <stdio.h>
#include <string.h>

CanvasGFX CalculatorApp::_gfx;
char CalculatorApp::_display[16] = "0";
double CalculatorApp::_num1 = 0;
double CalculatorApp::_num2 = 0;
char CalculatorApp::_op = '\0';
bool CalculatorApp::_newNum = true;

void CalculatorApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    clear();
}

void CalculatorApp::clear() {
    strcpy(_display, "0");
    _num1 = 0;
    _num2 = 0;
    _op = '\0';
    _newNum = true;
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void CalculatorApp::pressKey(char key) {
    AudioManager::playEffect(SoundEffect::UI_TICK);
    if (key >= '0' && key <= '9') {
        if (_newNum || strcmp(_display, "0") == 0) {
            snprintf(_display, sizeof(_display), "%c", key);
            _newNum = false;
        } else {
            if (strlen(_display) < 12) {
                strncat(_display, &key, 1);
            }
        }
    } else if (key == '.') {
        if (_newNum) {
            strcpy(_display, "0.");
            _newNum = false;
        } else if (!strchr(_display, '.')) {
            strncat(_display, ".", 1);
        }
    } else if (key == '+' || key == '-' || key == '*' || key == '/') {
        _num1 = atof(_display);
        _op = key;
        _newNum = true;
    } else if (key == '=') {
        calculate();
    }
}

void CalculatorApp::calculate() {
    if (_op == '\0') return;
    _num2 = atof(_display);
    double res = 0;
    switch (_op) {
        case '+': res = _num1 + _num2; break;
        case '-': res = _num1 - _num2; break;
        case '*': res = _num1 * _num2; break;
        case '/':
            if (_num2 == 0) {
                strcpy(_display, "Erro");
                _op = '\0';
                _newNum = true;
                AudioManager::playTone(180, 300);
                return;
            }
            res = _num1 / _num2;
            break;
    }
    snprintf(_display, sizeof(_display), "%.6g", res);
    if (strlen(_display) > 12) _display[12] = '\0';
    _op = '\0';
    _newNum = true;
    AudioManager::playEffect(SoundEffect::SUCCESS);
}

void CalculatorApp::onTap(int16_t x, int16_t y) {
    // Grade de botões 4x4 na calculadora
    if (y < 160) return;
    int row = (y - 160) / 76;
    int col = x / 102;
    if (row < 0 || row >= 4 || col < 0 || col >= 4) return;

    const char keys[4][4] = {
        {'7', '8', '9', '/'},
        {'4', '5', '6', '*'},
        {'1', '2', '3', '-'},
        {'C', '0', '=', '+'}
    };

    char k = keys[row][col];
    if (k == 'C') clear();
    else pressKey(k);
}

void CalculatorApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "CALCULADORA", p.accentSecondary, 2);
    }

    // Tela do visor
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 60, 370, 84, 16, p.bgCard);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(370, 95, _display, p.textPrimary, 4);
    }

    // Botões
    const char keys[4][4] = {
        {'7', '8', '9', '/'},
        {'4', '5', '6', '*'},
        {'1', '2', '3', '-'},
        {'C', '0', '=', '+'}
    };

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            int bx = 20 + c * 94;
            int by = 160 + r * 76;
            char label[2] = { keys[r][c], '\0' };
            uint16_t col = (keys[r][c] >= '0' && keys[r][c] <= '9') ? p.bgElevated : p.accentPrimary;
            if (_gfx.fillRoundRect) {
                _gfx.fillRoundRect(bx, by, 84, 66, 14, col);
            }
            if (_gfx.drawTextCentered) {
                _gfx.drawTextCentered(bx + 42, by + 22, label, (col == p.accentPrimary) ? 0x0000 : p.textPrimary, 3);
            }
        }
    }
}
