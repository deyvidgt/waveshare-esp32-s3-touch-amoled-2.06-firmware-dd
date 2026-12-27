#ifndef ACTIVITY_MANAGER_H
#define ACTIVITY_MANAGER_H

#include <Arduino.h>
#include <Preferences.h>
#include "../hardware/SensorManager.h"
#include "../hardware/RTCManager.h"

struct ActivityDayRecord {
    uint32_t steps;
    uint32_t distanceMeters;
    uint32_t activeMinutes;
    uint32_t calories;
};

class ActivityManager {
public:
    ActivityManager();
    void begin(SensorManager* sensorMgr, RTCManager* rtcMgr);
    void update();

    uint32_t getSteps() const { return currentSteps; }
    uint32_t getDistanceMeters() const { return distanceMeters; }
    uint32_t getCalories() const { return calories; }
    uint32_t getActiveMinutes() const { return activeMinutes; }

    uint32_t getDailyGoal() const { return dailyGoal; }
    void setDailyGoal(uint32_t goal);

    bool isSedentaryAlertEnabled() const { return sedentaryEnabled; }
    void setSedentaryAlertEnabled(bool enabled);
    uint32_t getSedentaryIntervalMinutes() const { return sedentaryIntervalMin; }
    void setSedentaryIntervalMinutes(uint32_t minutes);
    bool checkSedentaryAlert();

    ActivityDayRecord getHistory(int daysAgo) const; // 0 = hoje, 1 = ontem, etc.
    void saveToday();

private:
    SensorManager* sensorManager;
    RTCManager* rtcManager;
    Preferences prefs;

    uint32_t currentSteps;
    uint32_t distanceMeters;
    uint32_t calories;
    uint32_t activeMinutes;
    uint32_t strideLengthCm; // Comprimento padrão de passada: 70cm

    uint32_t dailyGoal;
    bool goalReachedNotified;

    bool sedentaryEnabled;
    uint32_t sedentaryIntervalMin;
    unsigned long lastMovementMillis;
    unsigned long lastActiveMinuteCheck;
    int lastRecordedDay;

    void loadPreferences();
    void savePreferences();
};

#endif // ACTIVITY_MANAGER_H
