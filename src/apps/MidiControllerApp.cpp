// src/apps/MidiControllerApp.cpp
#include "MidiControllerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <stdio.h>

CanvasGFX MidiControllerApp::_gfx;
int MidiControllerApp::_activeNote = -1;

void MidiControllerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _activeNote = -1;
}

void MidiControllerApp::playNote(int note) {
    _activeNote = note;
    // Frequências aproximadas para escala diatônica (C4 a C5)
    const uint16_t freqs[] = { 262, 294, 330, 349, 392, 440, 494, 523 };
    if (note >= 0 && note < 8) {
        AudioManager::playTone(freqs[note], 180);
    }
    VibrationManager::pulse(60);
}

void MidiControllerApp::onTap(int16_t x, int16_t y) {
    if (y < 120) return;
    int keyWidth = _gfx.width / 4;
    int col = x / keyWidth;
    int row = (y - 120) / 180;
    int note = row * 4 + col;
    if (note >= 0 && note < 8) {
        playNote(note);
    }
}

void MidiControllerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "CONTROLADOR MIDI", p.accentSecondary, 2);
    }

    const char* noteNames[] = { "C4 (Do)", "D4 (Re)", "E4 (Mi)", "F4 (Fa)", "G4 (Sol)", "A4 (La)", "B4 (Si)", "C5 (Do+)" };

    for (int i = 0; i < 8; i++) {
        int col = i % 4;
        int row = i / 4;
        int bx = 10 + col * 98;
        int by = 130 + row * 175;

        bool active = (_activeNote == i);
        uint16_t cardCol = active ? p.accentPrimary : p.bgCard;
        uint16_t txtCol = active ? 0x0000 : p.textPrimary;

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(bx, by, 92, 160, 16, cardCol);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(bx + 46, by + 80, noteNames[i], txtCol, 1);
        }
    }
}
