#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include <Arduino.h>

struct DateTime {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t day;
    uint8_t month;
    uint16_t year;
    uint8_t dayOfWeek; // 0-6 or 1-7
};

class RTCManager {
public:
    RTCManager();
    bool isInitialized() const { return initialized; }
    bool begin();
    String getTimeString();
    String getDateString();
    String getDayOfWeekString();
    DateTime getDateTime();
    int getHour();
    int getMinute();
    int getSecond();

private:
    bool initialized;
    uint8_t bcdToDec(uint8_t val);
};

#endif // RTC_MANAGER_H
