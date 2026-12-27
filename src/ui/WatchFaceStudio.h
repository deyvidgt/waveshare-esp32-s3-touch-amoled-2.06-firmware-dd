#pragma once
#include <Arduino.h>
#include "WatchFaces.h"

class WatchFaceStudio {
public:
    static void init(const CanvasGFX& gfx, WatchFaceID initialFace = WatchFaceID::MODULAR_ULTRA);
    static void nextFace();
    static void prevFace();
    static WatchFaceID getSelectedFace();
    static void setAodEnabled(bool enabled);
    static bool isAodEnabled();
    static void onTap(int16_t x, int16_t y);
    static void draw(const WatchTelemetry& telemetry);

private:
    static CanvasGFX _gfx;
    static WatchFaceID _selected;
    static bool _aodEnabled;
};
