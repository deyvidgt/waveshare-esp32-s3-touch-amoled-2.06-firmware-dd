// src/system/AnimationSettings.h
#pragma once
#include <Arduino.h>
#include <Preferences.h>

class AnimationSettings {
public:
    static void init();
    static bool areAnimationsEnabled();
    static void setAnimationsEnabled(bool enabled);
    static bool isFastSpeed();
    static void setFastSpeed(bool fast);

private:
    static Preferences _prefs;
    static bool _enabled;
    static bool _fast;
};
