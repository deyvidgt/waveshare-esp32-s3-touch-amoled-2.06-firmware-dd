// src/apps/GpioControllerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class GpioControllerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void togglePin(int pinIndex);
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static bool _pinStates[4];
};
