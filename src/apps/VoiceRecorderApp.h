// src/apps/VoiceRecorderApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class VoiceRecorderApp {
public:
    static void init(const CanvasGFX& gfx);
    static void toggleRecord();
    static void playRecord();
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static bool _recording;
    static bool _playing;
    static uint32_t _durationMs;
    static uint32_t _startMs;
};
