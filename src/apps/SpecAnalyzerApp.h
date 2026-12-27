// src/apps/SpecAnalyzerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class SpecAnalyzerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void update();
    static void draw();
private:
    static CanvasGFX _gfx;
    static uint8_t _bars[16];
};
