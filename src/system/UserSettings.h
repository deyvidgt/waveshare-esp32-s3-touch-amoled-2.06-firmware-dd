// src/system/UserSettings.h
#pragma once
#include <Arduino.h>
#include <Preferences.h>
#include "../ui/ThemeManager.h"
#include "../ui/WatchFaces.h"

struct UserPreferences {
    bool use24HourFormat = true;
    bool showDate = true;
    bool showBattery = true;
    bool showSteps = true;
    bool showBle = true;
    uint32_t customAccentColor = 0xFD20; // Laranja padrão
    WatchThemeID defaultTheme = WatchThemeID::APPLE_ULTRA_DARK;
    WatchFaceID defaultFace = WatchFaceID::MODULAR_ULTRA;
};

class UserSettings {
public:
    static void init();
    static void save();
    static void resetVisuals();
    static const UserPreferences& get();
    static void setUse24h(bool enabled);
    static void setShowDate(bool enabled);
    static void setShowBattery(bool enabled);
    static void setShowSteps(bool enabled);
    static void setShowBle(bool enabled);
    static void setDefaultTheme(WatchThemeID theme);
    static void setDefaultFace(WatchFaceID face);

private:
    static Preferences _prefs;
    static UserPreferences _settings;
};
