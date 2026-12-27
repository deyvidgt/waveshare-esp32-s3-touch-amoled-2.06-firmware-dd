// src/hardware/TouchManager.h
#pragma once
#include <Arduino.h>
#include <Wire.h>

class TouchManager {
public:
    static bool begin();
    static bool read(int16_t& x, int16_t& y);
    static bool isTouched();
    static bool isInitialized() { return _initialized; }

private:
    static bool _initialized;
    static int16_t _lastX;
    static int16_t _lastY;
    static bool _pressed;
};
