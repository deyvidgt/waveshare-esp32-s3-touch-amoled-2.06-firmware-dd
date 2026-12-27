#include "TamagotchiEvo.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <math.h>

CanvasGFX TamagotchiEvo::_gfx;
uint8_t TamagotchiEvo::_hunger = 80;
uint8_t TamagotchiEvo::_energy = 85;
uint8_t TamagotchiEvo::_happy = 90;
uint16_t TamagotchiEvo::_xp = 0;
bool TamagotchiEvo::_sleeping = false;
uint32_t TamagotchiEvo::_lastDecayMs = 0;

void TamagotchiEvo::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _lastDecayMs = millis();
}

const char* TamagotchiEvo::stageName() {
    if (_xp >= 120) return "MASTER PET (LV.3)";
    if (_xp >= 40)  return "JUVENIL (LV.2)";
    return "CRIA (LV.1)";
}

void TamagotchiEvo::feed() {
    _hunger = min<uint8_t>(100, _hunger + 25);
    _xp += 8;
    AudioManager::playEffect(SoundEffect::SUCCESS);
    VibrationManager::pulse(180);
}

void TamagotchiEvo::play() {
    if (_energy < 15) {
        AudioManager::playEffect(SoundEffect::UI_TICK);
        VibrationManager::pulse(80);
        return;
    }
    _energy -= 15;
    _happy = min<uint8_t>(100, _happy + 22);
    _hunger = (_hunger > 8) ? _hunger - 8 : 0;
    _xp += 12;
    AudioManager::playEffect(SoundEffect::NOTIFICATION);
    VibrationManager::pulse(250);
}

void TamagotchiEvo::sleepToggle() {
    _sleeping = !_sleeping;
    AudioManager::playEffect(SoundEffect::UI_TICK);
    VibrationManager::pulse(100);
}

void TamagotchiEvo::onTap(int16_t x, int16_t y) {
    if (y >= 412) {
        if (x < 138) feed();
        else if (x < 272) play();
        else sleepToggle();
    } else {
        // Tocar no pet acarinha e dá um leve feedback tátil
        _happy = min<uint8_t>(100, _happy + 3);
        VibrationManager::pulse(60);
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

void TamagotchiEvo::update() {
    uint32_t now = millis();
    if (now - _lastDecayMs < 15000) return;
    _lastDecayMs = now;

    if (_sleeping) {
        _energy = min<uint8_t>(100, _energy + 12);
        if (_energy >= 100) _sleeping = false; // Acorda revigorado
    } else {
        _hunger = (_hunger > 4) ? _hunger - 4 : 0;
        _happy  = (_happy > 3)  ? _happy - 3  : 0;
        _energy = (_energy > 3) ? _energy - 3 : 0;
    }
}

void TamagotchiEvo::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    // Título do estágio
    if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, 20, stageName(), p.accentPrimary, 2);

    // Barras de Status (Fome, Energia, Felicidade)
    uint8_t stats[3] = { _hunger, _energy, _happy };
    const char* names[3] = { "FOME", "ENER", "FELIZ" };
    for (int i = 0; i < 3; i++) {
        int x = 18 + i * 128;
        uint16_t barCol = stats[i] > 30 ? p.success : p.warning;
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(x, 56, 116, 26, 8, p.bgCard);
            _gfx.fillRoundRect(x, 56, (116 * stats[i]) / 100, 26, 8, barCol);
        }
        if (_gfx.drawTextCentered) _gfx.drawTextCentered(x + 58, 62, names[i], 0xFFFF, 1);
    }

    // Animação de flutuação suave baseada no tempo
    int floatOffsetY = _sleeping ? 0 : (int)(sinf(millis() * 0.003f) * 6.0f);
    int centerY = 245 + floatOffsetY;

    // Cor do pet baseada no estado emocional
    uint16_t petCol = _sleeping ? p.accentSecondary : (_happy > 70 ? p.accentPrimary : (_hunger < 30 ? p.warning : p.accentSecondary));
    if (_sleeping) petCol = 0x4208; // Tom azulado escuro de sono

    if (_gfx.fillCircle) {
        // Corpo principal do Pet
        _gfx.fillCircle(205, centerY, 82, petCol);
        // Orelhinhas / Antenas fofas
        _gfx.fillCircle(155, centerY - 55, 22, petCol);
        _gfx.fillCircle(255, centerY - 55, 22, petCol);

        if (_sleeping) {
            // Olhinhos fechados (Zz)
            if (_gfx.drawTextCentered) {
                _gfx.drawTextCentered(175, centerY - 10, "-", 0xFFFF, 2);
                _gfx.drawTextCentered(235, centerY - 10, "-", 0xFFFF, 2);
            }
        } else {
            // Olhos abertos expressivos
            uint16_t eyeCol = (_happy > 50) ? 0x0000 : 0xFFFF;
            _gfx.fillCircle(175, centerY - 12, 12, eyeCol);
            _gfx.fillCircle(235, centerY - 12, 12, eyeCol);
            // Brilho nos olhos
            _gfx.fillCircle(178, centerY - 15, 4, 0xFFFF);
            _gfx.fillCircle(238, centerY - 15, 4, 0xFFFF);

            // Bochechas coradas se feliz
            if (_happy > 60) {
                _gfx.fillCircle(158, centerY + 10, 8, p.warning);
                _gfx.fillCircle(252, centerY + 10, 8, p.warning);
            }
        }

        // Boca (Sorriso ou Triste)
        if (_sleeping) {
            // Boca dormindo
            if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, centerY + 15, "u", 0xFFFF, 2);
        } else if (_hunger < 30) {
            // Boca triste / faminto
            if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, centerY + 20, "n", 0xFFFF, 2);
        } else if (_happy > 70) {
            // Sorrisão alegre
            if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, centerY + 15, "v", 0xFFFF, 2);
        } else {
            // Neutro
            if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, centerY + 15, "_", 0xFFFF, 2);
        }
    }

    // Balão de fala / Status realista do Pet
    const char* speech = "Ola! Vamos brincar?";
    if (_sleeping) speech = "Zzz... Sonhando com doces";
    else if (_hunger < 25) speech = "Estou com muita fome! [COMER]";
    else if (_energy < 20) speech = "Estou exausto... Quero dormir";
    else if (_happy > 85) speech = "Estou super feliz! :D";
    else if (_happy < 30) speech = "Estou entediado... [JOGAR]";

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 352, speech, p.textPrimary, 2);
    }

    // Botões de Ação Inferiores
    const char* btns[3] = { "COMER", "JOGAR", _sleeping ? "ACORDAR" : "DORMIR" };
    for (int i = 0; i < 3; i++) {
        int x = 18 + i * 128;
        if (_gfx.fillRoundRect) _gfx.fillRoundRect(x, 412, 116, 68, 16, p.bgElevated);
        if (_gfx.drawTextCentered) _gfx.drawTextCentered(x + 58, 438, btns[i], p.textPrimary, 2);
    }
}
