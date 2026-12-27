// src/apps/LocationApp.cpp
#include "LocationApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>
#include <string.h>

CanvasGFX LocationApp::_gfx;
bool LocationApp::_fetching = false;
double LocationApp::_latitude = -23.5505;
double LocationApp::_longitude = -46.6333;
char LocationApp::_locationName[64] = "Localizacao indisponivel";

void LocationApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _fetching = false;
}

void LocationApp::updateLocation() {
    _fetching = true;
    AudioManager::playEffect(SoundEffect::UI_TICK);
    VibrationManager::pulse(100);

    // Esta placa nao tem GPS e nenhuma fonte de localizacao real esta implementada.
    // Nenhuma coordenada e inventada.
    _latitude = 0;
    _longitude = 0;
    snprintf(_locationName, sizeof(_locationName), "Localizacao indisponivel");

    _fetching = false;
    AudioManager::playEffect(SoundEffect::SUCCESS);
    VibrationManager::pulse(200);
}

void LocationApp::onTap(int16_t x, int16_t y) {
    if (y >= 360) {
        updateLocation();
    }
}

void LocationApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "LOCALIZAÇÃO (GPS/WIFI)", p.accentSecondary, 2);
    }

    // Card de Coordenadas
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 80, 370, 160, 20, p.bgCard);
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 120, _fetching ? "Buscando satélites / Wi-Fi..." : "Posição Atual:", p.textPrimary, 2);
        _gfx.drawTextCentered(205, 175, _locationName, p.textPrimary, 2);
    }

    // Informação da Origem
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 260, 370, 70, 16, p.bgElevated);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 295, "Fonte: nenhuma (sem GPS nesta placa)", p.textSecondary, 1);
    }

    // Botão Atualizar
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(20, 360, 370, 80, 22, p.accentPrimary);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 400, "ATUALIZAR POSIÇÃO", 0x0000, 2);
    }
}
