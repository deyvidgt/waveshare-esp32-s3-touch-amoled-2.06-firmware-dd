#ifndef SETTINGS_MANAGER_H
#define SETTINGS_MANAGER_H

#include <Arduino.h>

class SettingsManager {
public:
    SettingsManager();
    bool begin();
    void save();

    int brightness;
    int volume;
    bool is24Hour;
};

#endif // SETTINGS_MANAGER_H
