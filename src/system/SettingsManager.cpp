#include "SettingsManager.h"
#include <Preferences.h>

Preferences preferences;

SettingsManager::SettingsManager() : brightness(100), volume(50), is24Hour(true) {}

bool SettingsManager::begin() {
    preferences.begin("smartwatch", false);
    brightness = preferences.getInt("brightness", 100);
    volume = preferences.getInt("volume", 50);
    is24Hour = preferences.getBool("is24Hour", true);
    preferences.end();
    return true;
}

void SettingsManager::save() {
    preferences.begin("smartwatch", false);
    preferences.putInt("brightness", brightness);
    preferences.putInt("volume", volume);
    preferences.putBool("is24Hour", is24Hour);
    preferences.end();
}
