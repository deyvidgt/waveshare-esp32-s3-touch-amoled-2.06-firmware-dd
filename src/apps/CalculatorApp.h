// src/apps/CalculatorApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class CalculatorApp {
public:
    static void init(const CanvasGFX& gfx);
    static void pressKey(char key);
    static void clear();
    static void draw();
    static void onTap(int16_t x, int16_t y);

private:
    static CanvasGFX _gfx;
    static char _display[16];
    static double _num1;
    static double _num2;
    static char _op;
    static bool _newNum;
    static void calculate();
};
