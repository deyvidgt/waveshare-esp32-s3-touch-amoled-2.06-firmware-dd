#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include "../config/PinConfig.h"
#include "../config/BoardConfig.h"

class DisplayManager {
public:
    DisplayManager();
    bool begin();
    void testColors();
    void handler();
    bool isInitialized() const { return initialized; }
    Arduino_GFX* getGfx();

private:
    bool initialized;
    Arduino_DataBus *bus;
    Arduino_GFX *gfx;
};

#endif // DISPLAY_MANAGER_H
