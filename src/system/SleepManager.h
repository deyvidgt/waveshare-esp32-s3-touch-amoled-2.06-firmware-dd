#ifndef SLEEP_MANAGER_H
#define SLEEP_MANAGER_H

#include <Arduino.h>

class SleepManager {
public:
    SleepManager();
    void begin();
    void goToSleep();
    void wakeUp();
    bool isScreenOff();

private:
    bool screenOff;
};

#endif // SLEEP_MANAGER_H
