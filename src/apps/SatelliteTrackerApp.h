// src/apps/SatelliteTrackerApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class SatelliteTrackerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static int _selectedSat;
};
