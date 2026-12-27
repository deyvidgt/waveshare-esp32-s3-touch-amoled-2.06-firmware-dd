#pragma once
#include <Arduino.h>

enum class ScreenID {
    WATCHFACE = 0,
    APP_LAUNCHER,
    CONTROL_CENTER,
    NOTIFICATIONS,
    WIDGET_CARDS,
    APP_ACTIVE,
    WATCHFACE_STUDIO,
    AOD_SCREEN
};

enum class SwipeDir {
    NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Navigation {
public:
    static constexpr int MAX_STACK = 8;
    static void init();
    static void push(ScreenID screen);
    static void pop();
    static void goHome();
    static ScreenID current();
    static SwipeDir detectSwipe(int16_t startX, int16_t startY, int16_t endX, int16_t endY, uint32_t durationMs);
    static void handleGesture(SwipeDir dir, int16_t startX, int16_t startY);

private:
    static ScreenID _stack[MAX_STACK];
    static int _top;
};
