// src/apps/WelcomeSetupApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

class WelcomeSetupApp {
public:
    static void init(const CanvasGFX& gfx);
    static bool isCompleted();
    static void setCompleted(bool completed);
    static String getUserName();
    static void setUserName(const char* name);
    static void pressKey(char key);
    static void backspace();
    static void onTap(int16_t x, int16_t y);
    static void draw();

private:
    static CanvasGFX _gfx;
    static Preferences _prefs;
    static char _nameBuffer[24];
    static bool _completed;
    static void drawKeyboard();
};
