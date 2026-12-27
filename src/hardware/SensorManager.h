#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>

class SensorManager {
public:
    SensorManager();
    bool begin();
    void update();
    uint32_t getSteps();
    bool isInitialized() const { return initialized; }
    float getAccX() const { return accX; }
    float getAccY() const { return accY; }
    float getAccZ() const { return accZ; }
    float getGyroX() const { return gyroX; }
    float getGyroY() const { return gyroY; }
    float getGyroZ() const { return gyroZ; }
    float getTemperature() const { return temperature; }

private:
    bool initialized;
    uint8_t imuAddr = 0x6B;
    uint32_t steps;
    float accX, accY, accZ;
    float gyroX, gyroY, gyroZ;
    float temperature;
};

#endif // SENSOR_MANAGER_H
