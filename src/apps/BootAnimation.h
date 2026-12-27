// src/apps/BootAnimation.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class BootAnimation {
public:
    static void init(const CanvasGFX& gfx);
    static void update();
    static void draw();
    static bool isFinished();
    static void reset();

private:
    static CanvasGFX _gfx;
    static uint32_t _startTime;
    static float _angle;
    static bool _finished;
};
