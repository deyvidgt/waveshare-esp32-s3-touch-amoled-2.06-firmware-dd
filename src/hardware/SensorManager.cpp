#include "SensorManager.h"
#include "../config/PinConfig.h"
#include <Wire.h>

#define QMI8658_SLAVE_ADDRESS_1 0x6B
#define QMI8658_SLAVE_ADDRESS_2 0x6A

SensorManager::SensorManager() : initialized(false), steps(0), accX(0), accY(0), accZ(0), gyroX(0), gyroY(0), gyroZ(0), temperature(25.0f) {}

bool SensorManager::begin() {
    Serial.print("[IMU QMI8658] Inicializando acelerometro/giroscopio... ");

    uint8_t addr = 0;
    Wire.beginTransmission(QMI8658_SLAVE_ADDRESS_1);
    if (Wire.endTransmission() == 0) {
        addr = QMI8658_SLAVE_ADDRESS_1;
        initialized = true;
        Serial.println("OK (Detectado em 0x6B)");
    } else {
        Wire.beginTransmission(QMI8658_SLAVE_ADDRESS_2);
        if (Wire.endTransmission() == 0) {
            addr = QMI8658_SLAVE_ADDRESS_2;
            initialized = true;
            Serial.println("OK (Detectado em 0x6A)");
        } else {
            initialized = false;
            Serial.println("ERRO (QMI8658 não respondeu em 0x6B nem 0x6A)");
        }
    }

    imuAddr = addr;
    if (initialized) {
        // Configuração básica do QMI8658: Reset e ativação de Acelerômetro e Giroscópio
        Wire.beginTransmission(addr);
        Wire.write(0x60); // WHO_AM_I ou CTRL1
        Wire.endTransmission(false);
        Wire.requestFrom(addr, (uint8_t)1);
        if (Wire.available()) {
            uint8_t chipId = Wire.read();
            Serial.printf("[IMU QMI8658] Chip ID lido: 0x%02X\n", chipId);
        }

        // CTRL7: Enable Accel & Gyro
        Wire.beginTransmission(addr);
        Wire.write(0x08); // CTRL7 register
        Wire.write(0x03); // Enable Accel(bit0) & Gyro(bit1)
        Wire.endTransmission();
    }

    return initialized;
}

// Passos: detector de picos no modulo da aceleracao, com linha de base lenta (gravidade).
// Conta apenas apos 4 picos ritmados (300 ms a 1200 ms entre eles), para ignorar gestos soltos.
// A escala (+-4 g) e o limiar precisam de calibracao na placa.
void SensorManager::update() {
    if (!initialized) return;
    static float stepBase = 1.0f;
    static uint32_t stepLast = 0;
    static int stepStreak = 0;
    static bool stepArmed = false;

    uint8_t d[6];
    Wire.beginTransmission(imuAddr);
    Wire.write(0x35);                       // AX_L: 6 bytes X, Y, Z
    if (Wire.endTransmission(false) != 0) return;
    if (Wire.requestFrom(imuAddr, (uint8_t)6) != 6) return;
    for (int i = 0; i < 6; i++) d[i] = Wire.read();
    accX = (int16_t)(d[0] | d[1] << 8) * 4.0f / 32768.0f;
    accY = (int16_t)(d[2] | d[3] << 8) * 4.0f / 32768.0f;
    accZ = (int16_t)(d[4] | d[5] << 8) * 4.0f / 32768.0f;

    float m = sqrtf(accX * accX + accY * accY + accZ * accZ);
    stepBase += (m - stepBase) * 0.01f;
    float dev = m - stepBase;
    uint32_t now = millis();
    if (dev < 0.1f) stepArmed = true;
    if (stepArmed && dev > 0.25f) {
        stepArmed = false;
        uint32_t dt = now - stepLast;
        if (dt >= 300) {
            stepStreak = (dt <= 1200) ? stepStreak + 1 : 1;
            stepLast = now;
            if (stepStreak >= 4) steps++;
        }
    }
}

uint32_t SensorManager::getSteps() { return steps; }
