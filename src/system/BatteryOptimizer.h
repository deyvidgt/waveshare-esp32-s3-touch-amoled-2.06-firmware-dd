#ifndef BATTERY_OPTIMIZER_H
#define BATTERY_OPTIMIZER_H

#include <Arduino.h>

enum PowerProfile {
    PROFILE_ULTRA_ECO,
    PROFILE_ECO,
    PROFILE_NORMAL,
    PROFILE_PERFORMANCE
};

class BatteryOptimizer {
public:
    BatteryOptimizer();
    void setProfile(PowerProfile profile);
    PowerProfile getProfile();
    void applyOptimizations();

private:
    PowerProfile currentProfile;
};

#endif // BATTERY_OPTIMIZER_H
