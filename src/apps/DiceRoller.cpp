#include "DiceRoller.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX DiceRoller::_gfx;
DiceSides DiceRoller::_sides = DiceSides::D20;
uint8_t DiceRoller::_value = 20;
uint8_t DiceRoller::_history[4] = {0};
uint8_t DiceRoller::_historyCount = 0;
bool DiceRoller::_rolling = false;
uint32_t DiceRoller::_rollStartMs = 0;
uint32_t DiceRoller::_lastTickMs = 0;

void DiceRoller::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    randomSeed((uint32_t)micros() ^ (uint32_t)millis());
    _value = (uint8_t)_sides;
}

void DiceRoller::setSides(DiceSides sides) {
    _sides = sides;
    _value = (uint8_t)_sides;
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void DiceRoller::pushHistory(uint8_t val) {
    for (int i = 3; i > 0; i--) _history[i] = _history[i - 1];
    _history[0] = val;
    if (_historyCount < 4) _historyCount++;
}

void DiceRoller::roll() {
    _rolling = true;
    _rollStartMs = millis();
    _lastTickMs = 0;
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void DiceRoller::update() {
    if (!_rolling) return;
    uint32_t now = millis();
    if (now - _lastTickMs >= 65) {
        _lastTickMs = now;
        _value = (uint8_t)random(1, (uint8_t)_sides + 1);
        AudioManager::playTone(900 + (_value * 25), 14);
    }
    if (now - _rollStartMs >= 650) {
        _rolling = false;
        _value = (uint8_t)random(1, (uint8_t)_sides + 1);
        pushHistory(_value);
        AudioManager::playEffect(_value == (uint8_t)_sides ? SoundEffect::SUCCESS : SoundEffect::NOTIFICATION);
    }
}

void DiceRoller::onTap(int16_t x, int16_t y) {
    if (y >= 64 && y <= 126) {
        if (x < 138) setSides(DiceSides::D6);
        else if (x < 272) setSides(DiceSides::D12);
        else setSides(DiceSides::D20);
        return;
    }
    if (y >= 145 && y <= 465) {
        roll();
    }
}

void DiceRoller::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 22, "DICE ROLLER", p.accentPrimary, 2);
    }

    const DiceSides opts[3] = { DiceSides::D6, DiceSides::D12, DiceSides::D20 };
    const char* labels[3] = { "D6", "D12", "D20" };
    for (int i = 0; i < 3; i++) {
        int x = 18 + i * 128;
        bool active = (_sides == opts[i]);
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(x, 64, 116, 56, 14, active ? p.accentPrimary : p.bgCard);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(x + 58, 82, labels[i], active ? 0x0000 : p.textPrimary, 2);
        }
    }

    uint16_t badgeCol = (_value == (uint8_t)_sides && !_rolling) ? p.success : p.bgElevated;
    if (_gfx.fillCircle) _gfx.fillCircle(205, 255, 102, badgeCol);
    if (_gfx.drawCircle) _gfx.drawCircle(205, 255, 102, p.accentSecondary);

    char valBuf[6];
    snprintf(valBuf, sizeof(valBuf), "%u", _value);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 226, valBuf, (_value == (uint8_t)_sides && !_rolling) ? 0x0000 : p.textPrimary, 5);
    }

    char histBuf[36] = "Hist: ";
    for (int i = 0; i < _historyCount; i++) {
        char item[8];
        snprintf(item, sizeof(item), "%u%s", _history[i], (i < _historyCount - 1) ? " | " : "");
        strlcat(histBuf, item, sizeof(histBuf));
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 378, histBuf, p.textSecondary, 2);
    }

    if (_gfx.fillRoundRect) _gfx.fillRoundRect(24, 416, 362, 64, 18, p.accentPrimary);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 438, _rolling ? "A ROLAR..." : "ROLAR DADO", 0x0000, 2);
    }
}

uint8_t DiceRoller::lastValue() { return _value; }
