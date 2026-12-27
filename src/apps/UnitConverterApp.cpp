// src/apps/UnitConverterApp.cpp
#include "UnitConverterApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX UnitConverterApp::_gfx;
int UnitConverterApp::_category = 0;
double UnitConverterApp::_value = 10.0;

void UnitConverterApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _category = 0;
    _value = 10.0;
}

void UnitConverterApp::onTap(int16_t x, int16_t y) {
    // Top category selector
    if (y < 80) {
        _category = (_category + 1) % 6;
        AudioManager::playEffect(SoundEffect::UI_TICK);
        return;
    }
    // Value modifier buttons (+ / -)
    if (y >= 360 && y <= 440) {
        if (x < 205) _value = (_value > 1.0) ? _value - 1.0 : 0.0;
        else _value += 1.0;
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

void UnitConverterApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    const char* catNames[] = {"Comprimento", "Velocidade", "Volume", "Área", "Moeda", "Temperatura"};
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 30, catNames[_category], p.accentPrimary, 2);
    }

    char valBuf[32];
    snprintf(valBuf, sizeof(valBuf), "Valor Base: %.1f", _value);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 100, valBuf, p.textPrimary, 2);
    }

    char conv1[48], conv2[48], conv3[48];
    if (_category == 0) { // Comprimento
        snprintf(conv1, sizeof(conv1), "%.3f m = %.1f cm", _value, _value * 100.0);
        snprintf(conv2, sizeof(conv2), "%.3f km = %.0f mm", _value / 1000.0, _value * 1000.0);
        snprintf(conv3, sizeof(conv3), "Milhas: %.4f mi", _value * 0.000621371);
    } else if (_category == 1) { // Velocidade
        snprintf(conv1, sizeof(conv1), "%.1f km/h", _value);
        snprintf(conv2, sizeof(conv2), "%.1f mph", _value * 0.621371);
        snprintf(conv3, sizeof(conv3), "%.1f m/s", _value / 3.6);
    } else if (_category == 2) { // Volume
        snprintf(conv1, sizeof(conv1), "%.1f Litros", _value);
        snprintf(conv2, sizeof(conv2), "%.1f mL", _value * 1000.0);
        snprintf(conv3, sizeof(conv3), "%.3f m³", _value / 1000.0);
    } else if (_category == 3) { // Área
        snprintf(conv1, sizeof(conv1), "%.1f m²", _value);
        snprintf(conv2, sizeof(conv2), "%.4f Hectares", _value * 0.0001);
        snprintf(conv3, sizeof(conv3), "Acres: %.4f", _value * 0.000247105);
    } else if (_category == 4) { // Moeda (Exemplo taxas fixas)
        snprintf(conv1, sizeof(conv1), "R$ %.2f (BRL)", _value);
        snprintf(conv2, sizeof(conv2), "$ %.2f (USD)", _value * 0.18);
        snprintf(conv3, sizeof(conv3), "€ %.2f (EUR)", _value * 0.16);
    } else { // Temperatura
        snprintf(conv1, sizeof(conv1), "%.1f °C", _value);
        snprintf(conv2, sizeof(conv2), "%.1f °F", (_value * 9.0 / 5.0) + 32.0);
        snprintf(conv3, sizeof(conv3), "%.1f K", _value + 273.15);
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 170, conv1, p.textPrimary, 2);
        _gfx.drawTextCentered(205, 220, conv2, p.textSecondary, 2);
        _gfx.drawTextCentered(205, 270, conv3, p.accentSecondary, 2);
    }

    // Botões de ajuste
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(30, 375, 160, 50, 12, p.bgCard);
        _gfx.fillRoundRect(220, 375, 160, 50, 12, p.accentPrimary);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(110, 392, "- Menos", 0xFFFF, 2);
        _gfx.drawTextCentered(300, 392, "+ Mais", 0x0000, 2);
    }
}
