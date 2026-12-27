#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

enum class DiceSides : uint8_t {
    D6 = 6,
    D12 = 12,
    D20 = 20
};

class DiceRoller {
public:
    static void init(const CanvasGFX& gfx);
    static void setSides(DiceSides sides);
    static void roll();
    static void update();
    static void onTap(int16_t x, int16_t y);
    static void draw();
    static uint8_t lastValue();

private:
    static CanvasGFX _gfx;
    static DiceSides _sides;
    static uint8_t _value;
    static uint8_t _history[4];
    static uint8_t _historyCount;
    static bool _rolling;
    static uint32_t _rollStartMs;
    static uint32_t _lastTickMs;
    static void pushHistory(uint8_t val);
};
