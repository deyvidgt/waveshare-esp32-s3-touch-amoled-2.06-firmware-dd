#ifndef CONTROL_CENTER_H
#define CONTROL_CENTER_H

#include <Arduino.h>
#include "../hardware/DisplayManager.h"
#include "../hardware/PowerManager.h"

class ControlCenter {
public:
    ControlCenter();
    void begin(DisplayManager* dispMgr, PowerManager* pwrMgr);
    void render(bool wifiState, bool btState, int brightness, bool powerSaving);
    int handleTouch(uint16_t tx, uint16_t ty, bool* wifiState, bool* btState, int* brightness, bool* powerSaving);

private:
    DisplayManager* displayManager;
    PowerManager* powerManager;
    void printUtf8Safe(Arduino_GFX* gfx, const String& str);
};

#endif // CONTROL_CENTER_H
