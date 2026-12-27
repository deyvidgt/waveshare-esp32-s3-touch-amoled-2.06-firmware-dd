// src/ui/LockScreen.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

struct LockSettings {
    bool autoLockEnabled = true;
    uint32_t timeoutSeconds = 30; // 15, 30, 60, 300
    bool showNotifications = false;
    bool showUserName = true;
};

class LockScreen {
public:
    static void init(const CanvasGFX& gfx);
    static void lock();
    static void unlock();
    static bool isLocked();
    static void setLocked(bool locked);
    static void updateActivity();
    static void checkAutoLock(uint32_t activeMinutesOrMs);
    static void onTouchDrag(int16_t dx, int16_t dy);
    static void onTouchUp();
    static void draw(const struct WatchTelemetry& telemetry);
    static const LockSettings& getSettings();
    static void saveSettings(const LockSettings& settings);

private:
    static CanvasGFX _gfx;
    static bool _locked;
    static uint32_t _lastActivityMs;
    static float _dragOffset;
    static LockSettings _settings;
    static Preferences _prefs;
};
