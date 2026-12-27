// src/apps/MidiControllerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class MidiControllerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void playNote(int note);
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static int _activeNote;
};
