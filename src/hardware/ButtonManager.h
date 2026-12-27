// src/hardware/ButtonManager.h
#pragma once
#include <Arduino.h>

enum class ButtonID {
    PWR = 0,
    BOOT = 1
};

enum class ButtonEvent {
    NONE = 0,
    SHORT_PRESS,
    LONG_PRESS
};

class ButtonManager {
public:
    static void init();
    static void update();
    static ButtonEvent getEvent(ButtonID btn);
    static bool isPressed(ButtonID btn);

private:
    static uint32_t _pwrDownMs;
    static uint32_t _bootDownMs;
    static bool _pwrStateLast;
    static bool _bootStateLast;
    static ButtonEvent _pwrEvent;
    static ButtonEvent _bootEvent;
    static bool _pwrLongFired;
    static bool _bootLongFired;
    static bool _bootPinBootstrapped;
};
