#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class TamagotchiEvo {
public:
    static void init(const CanvasGFX& gfx);
    static void feed();
    static void play();
    static void sleepToggle();
    static void onTap(int16_t x, int16_t y);
    static void update();
    static void draw();

private:
    static CanvasGFX _gfx;
    static uint8_t _hunger;   // 0..100
    static uint8_t _energy;   // 0..100
    static uint8_t _happy;    // 0..100
    static uint16_t _xp;
    static bool _sleeping;
    static uint32_t _lastDecayMs;
    static const char* stageName();
};
