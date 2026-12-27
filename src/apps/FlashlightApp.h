// src/apps/FlashlightApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class FlashlightApp {
public:
    static void init(const CanvasGFX& gfx);
    static void toggleBrightness();
    static uint8_t getBrightness();
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static uint8_t _level; // 1: Baixo, 2: Médio, 3: Máximo (Branco puro)
};
