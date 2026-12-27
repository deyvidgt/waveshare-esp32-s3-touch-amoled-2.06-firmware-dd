// src/system/GlobalInputManager.h
#pragma once
#include <Arduino.h>
#include "../hardware/ButtonManager.h"

class GlobalInputManager {
public:
    static void init();
    static void update();
    static bool handleGlobalNavigation(ButtonID btn, ButtonEvent ev);
    static int getFocusedIndex();
    static void setFocusMax(int maxItems);
    static void resetFocus();

private:
    static int _focusIndex;
    static int _focusMax;
    static void handlePowerButton(ButtonEvent ev);
    static void handleBootButton(ButtonEvent ev);
};
