// src/apps/MusicPlayerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class MusicPlayerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void draw();
private:
    static CanvasGFX _gfx;
    static bool _isPlaying;
    static char _trackTitle[32];
    static char _artist[32];
};
