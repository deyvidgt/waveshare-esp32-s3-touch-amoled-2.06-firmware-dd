#ifndef BACKGROUND_MANAGER_H
#define BACKGROUND_MANAGER_H

#include <Arduino.h>

class BackgroundManager {
public:
    BackgroundManager();
    void begin();
    void setBackground(uint8_t bgId);
    uint8_t getBackground();

private:
    uint8_t currentBgId;
};

#endif // BACKGROUND_MANAGER_H
