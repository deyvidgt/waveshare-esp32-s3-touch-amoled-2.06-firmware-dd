#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <Arduino.h>

class PowerManager {
public:
    PowerManager();
    bool begin();
    void update();
    bool isInitialized() const { return initialized; }
    int getBatteryPercent();
    bool isCharging();
    int getBatteryVoltage();
    bool isLowBattery();

    // Configurações de Economia de Energia (Fase 16)
    bool powerSavingMode;
    int screenTimeoutSeconds; // Ex: 30 segundos
    unsigned long lastActivityMillis;
    void setPowerSaving(bool enable);
    void registerActivity();
    bool shouldSleep();

private:
    bool initialized;
};

#endif // POWER_MANAGER_H
