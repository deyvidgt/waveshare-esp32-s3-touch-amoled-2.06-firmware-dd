#ifndef CLOCK_APP_H
#define CLOCK_APP_H

#include <Arduino.h>
#include "../hardware/DisplayManager.h"
#include "../hardware/RTCManager.h"

class ClockApp {
public:
    ClockApp();
    void init(DisplayManager* dispMgr, RTCManager* rtcMgr);
    void draw();
    void updateIfNeeded();

private:
    DisplayManager* displayManager;
    RTCManager* rtcManager;
    String lastTimeString;
    String lastDateString;
    String lastDayOfWeek;
};

#endif // CLOCK_APP_H
