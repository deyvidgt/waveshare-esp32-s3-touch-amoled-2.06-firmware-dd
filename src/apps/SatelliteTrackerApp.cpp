// src/apps/SatelliteTrackerApp.cpp
#include "SatelliteTrackerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>
#include <math.h>

CanvasGFX SatelliteTrackerApp::_gfx;
int SatelliteTrackerApp::_selectedSat = 0;

void SatelliteTrackerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _selectedSat = 0;
}

void SatelliteTrackerApp::onTap(int16_t x, int16_t y) {
    if (y >= 380) {
        _selectedSat = (_selectedSat + 1) % 3;
        AudioManager::playEffect(SoundEffect::UI_TICK);
        VibrationManager::pulse(60);
    }
}

void SatelliteTrackerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "SATELITE (SIMULACAO)", p.warning, 2);
    }

    // Radar / Visão Celeste
    int cx = 205, cy = 230, radius = 120;
    if (_gfx.drawCircle) {
        _gfx.drawCircle(cx, cy, radius, p.bgCard);
        _gfx.drawCircle(cx, cy, radius * 2 / 3, p.bgElevated);
        _gfx.drawCircle(cx, cy, radius / 3, p.bgElevated);
    }

    // Posições simuladas de satélites no radar
    float angle = millis() * 0.001f;
    int satX1 = cx + (int)(cosf(angle) * 70);
    int satY1 = cy + (int)(sinf(angle) * 70);
    int satX2 = cx + (int)(cosf(angle * 1.5f + 2.0f) * 95);
    int satY2 = cy + (int)(sinf(angle * 1.5f + 2.0f) * 95);

    if (_gfx.fillCircle) {
        _gfx.fillCircle(satX1, satY1, 8, p.accentPrimary);
        _gfx.fillCircle(satX2, satY2, 6, p.warning);
        _gfx.fillCircle(cx, cy, 5, 0xFFFF); // Posição atual (usuário)
    }

    const char* satNames[] = { "ISS (Estacao Espacial)", "Hubble Space Telescope", "Starlink-G4" };
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 360, satNames[_selectedSat], p.textPrimary, 2);
        _gfx.drawTextCentered(205, 420, "Toque para alternar satelite", p.textPrimary, 1);
    }
}
