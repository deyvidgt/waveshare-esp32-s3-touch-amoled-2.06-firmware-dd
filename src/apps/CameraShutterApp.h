// src/apps/CameraShutterApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class CameraShutterApp {
public:
    static void init(const CanvasGFX& gfx);
    static void triggerShot();
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static bool _shotTaken;
    static uint32_t _shotTimer;
};
