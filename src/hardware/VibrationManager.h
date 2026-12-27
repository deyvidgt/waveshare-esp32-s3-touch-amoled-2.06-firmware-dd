#ifndef VIBRATION_MANAGER_H
#define VIBRATION_MANAGER_H

#include <Arduino.h>
#include "../config/PinConfig.h"

class VibrationManager {
public:
    static void init() {
        #if defined(ENABLE_VIBRATION) && ENABLE_VIBRATION && defined(VIB_PIN)
        pinMode(VIB_PIN, OUTPUT);
        digitalWrite(VIB_PIN, LOW);
        #endif
    }

    static void pulse(uint32_t durationMs = 200) {
        #if defined(ENABLE_VIBRATION) && ENABLE_VIBRATION && defined(VIB_PIN)
        digitalWrite(VIB_PIN, HIGH);
        delay(durationMs);
        digitalWrite(VIB_PIN, LOW);
        #else
        (void)durationMs; // motor/pino ainda não validados nesta revisão da placa
        #endif
    }
};

#endif // VIBRATION_MANAGER_H
