// src/system/UserSettings.cpp
#include "UserSettings.h"

Preferences UserSettings::_prefs;
UserPreferences UserSettings::_settings;

void UserSettings::init() {
    _prefs.begin("user_settings", false);
    _settings.use24HourFormat = _prefs.getBool("use24h", true);
    _settings.showDate = _prefs.getBool("showDate", true);
    _settings.showBattery = _prefs.getBool("showBat", true);
    _settings.showSteps = _prefs.getBool("showSteps", true);
    _settings.showBle = _prefs.getBool("showBle", true);
    _settings.customAccentColor = _prefs.getUInt("accent", 0xFD20);
    _settings.defaultTheme = (WatchThemeID)_prefs.getUChar("theme", (uint8_t)WatchThemeID::APPLE_ULTRA_DARK);
    _settings.defaultFace = (WatchFaceID)_prefs.getUChar("face", (uint8_t)WatchFaceID::MODULAR_ULTRA);
}

void UserSettings::save() {
    _prefs.putBool("use24h", _settings.use24HourFormat);
    _prefs.putBool("showDate", _settings.showDate);
    _prefs.putBool("showBat", _settings.showBattery);
    _prefs.putBool("showSteps", _settings.showSteps);
    _prefs.putBool("showBle", _settings.showBle);
    _prefs.putUInt("accent", _settings.customAccentColor);
    _prefs.putUChar("theme", (uint8_t)_settings.defaultTheme);
    _prefs.putUChar("face", (uint8_t)_settings.defaultFace);
}

void UserSettings::resetVisuals() {
    _settings = UserPreferences();
    save();
}

const UserPreferences& UserSettings::get() {
    return _settings;
}

void UserSettings::setUse24h(bool enabled) { _settings.use24HourFormat = enabled; save(); }
void UserSettings::setShowDate(bool enabled) { _settings.showDate = enabled; save(); }
void UserSettings::setShowBattery(bool enabled) { _settings.showBattery = enabled; save(); }
void UserSettings::setShowSteps(bool enabled) { _settings.showSteps = enabled; save(); }
void UserSettings::setShowBle(bool enabled) { _settings.showBle = enabled; save(); }
void UserSettings::setDefaultTheme(WatchThemeID theme) { _settings.defaultTheme = theme; save(); }
void UserSettings::setDefaultFace(WatchFaceID face) { _settings.defaultFace = face; save(); }
