#include "RTCManager.h"
#include "../config/PinConfig.h"
#include <Wire.h>

#define PCF85063_SLAVE_ADDRESS 0x51
#define PCF85063_REG_SEC       0x04

RTCManager::RTCManager() : initialized(false) {}

bool RTCManager::begin() {
    Serial.print("[RTC PCF85063] Inicializando no endereco I2C 0x51... ");

    Wire.beginTransmission(PCF85063_SLAVE_ADDRESS);
    byte error = Wire.endTransmission();

    if (error == 0) {
        initialized = true;
        Serial.println("OK (Detectado)");
    } else {
        initialized = false;
        Serial.printf("ERRO (Codigo I2C: %d)\n", error);
    }
    return initialized;
}

uint8_t RTCManager::bcdToDec(uint8_t val) {
    return (val / 16 * 10) + (val % 16);
}

DateTime RTCManager::getDateTime() {
    DateTime dt = {12, 0, 0, 1, 1, 2026, 3};
    if (!initialized) return dt;

    Wire.beginTransmission(PCF85063_SLAVE_ADDRESS);
    Wire.write(PCF85063_REG_SEC);
    if (Wire.endTransmission(false) != 0) return dt;

    if (Wire.requestFrom(PCF85063_SLAVE_ADDRESS, (uint8_t)7) == 7) {
        uint8_t sec = Wire.read() & 0x7F;
        uint8_t min = Wire.read() & 0x7F;
        uint8_t hr  = Wire.read() & 0x3F;
        uint8_t day = Wire.read() & 0x3F;
        uint8_t wkd = Wire.read() & 0x07;
        uint8_t mth = Wire.read() & 0x1F;
        uint8_t yr  = Wire.read();

        dt.second = bcdToDec(sec);
        dt.minute = bcdToDec(min);
        dt.hour   = bcdToDec(hr);
        dt.day    = bcdToDec(day);
        dt.month  = bcdToDec(mth);
        dt.year   = 2000 + bcdToDec(yr);
        dt.dayOfWeek = wkd;
    }
    return dt;
}

String RTCManager::getTimeString() {
    DateTime dt = getDateTime();
    char buf[10];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", dt.hour, dt.minute, dt.second);
    return String(buf);
}

String RTCManager::getDateString() {
    DateTime dt = getDateTime();
    char buf[12];
    snprintf(buf, sizeof(buf), "%02d/%02d/%04d", dt.day, dt.month, dt.year);
    return String(buf);
}

String RTCManager::getDayOfWeekString() {
    DateTime dt = getDateTime();
    const char* days[7] = {"Domingo", "Segunda-feira", "Terça-feira", "Quarta-feira", "Quinta-feira", "Sexta-feira", "Sábado"};
    uint8_t idx = dt.dayOfWeek % 7;
    return String(days[idx]);
}

int RTCManager::getHour() {
    return getDateTime().hour;
}

int RTCManager::getMinute() {
    return getDateTime().minute;
}

int RTCManager::getSecond() {
    return getDateTime().second;
}
