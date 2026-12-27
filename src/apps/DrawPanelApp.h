// src/apps/DrawPanelApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class DrawPanelApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void onDrag(int16_t x, int16_t y);
    static void draw();
private:
    static CanvasGFX _gfx;
    static uint16_t _currentColor;
    static bool _drawing;
    static int16_t _lastX, _lastY;
};
