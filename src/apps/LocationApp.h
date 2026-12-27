// src/apps/LocationApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class LocationApp {
public:
    static void init(const CanvasGFX& gfx);
    static void updateLocation();
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static bool _fetching;
    static double _latitude;
    static double _longitude;
    static char _locationName[64];
};
