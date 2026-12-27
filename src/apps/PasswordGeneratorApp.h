// src/apps/PasswordGeneratorApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class PasswordGeneratorApp {
public:
    static void init(const CanvasGFX& gfx);
    static void generate();
    static void toggleUpper();
    static void toggleNumbers();
    static void toggleSymbols();
    static void onTap(int16_t x, int16_t y);
    static void draw();
    static const char* getPassword();

private:
    static CanvasGFX _gfx;
    static char _password[32];
    static bool _useUpper;
    static bool _useNumbers;
    static bool _useSymbols;
    static uint8_t _length;
};
