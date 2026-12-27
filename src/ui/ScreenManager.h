#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include <Arduino.h>

class ScreenManager {
public:
    ScreenManager();
    void begin();
    void setScreen(uint8_t screenId);

private:
    uint8_t currentScreen;
};

#endif // SCREEN_MANAGER_H
