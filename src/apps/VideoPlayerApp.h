// src/apps/VideoPlayerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class VideoPlayerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void draw();
private:
    static CanvasGFX _gfx;
    static bool _isPlaying;
};
