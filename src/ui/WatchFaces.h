#pragma once
#include <Arduino.h>
#include "MenuManager.h"

enum class WatchFaceID {
    MODULAR_ULTRA = 0,
    GARMIN_TACTICAL,
    NOTHING_DOT,
    CASIO_RETRO,
    ANALOG_CHRONO,
    COUNT
};

struct WatchTelemetry {
    uint8_t hour = 12;
    uint8_t minute = 30;
    uint8_t second = 0;
    uint8_t day = 25;
    uint8_t month = 12;
    const char* weekday = "SEX";
    uint8_t batteryPct = 88;
    uint32_t steps = 6420;
    int8_t tempC = 29;
    bool bleConnected = false;
};

class WatchFaces {
public:
    static void init(const CanvasGFX& gfx);
    static void draw(WatchFaceID id, const WatchTelemetry& data, bool aodMode = false);
    static const char* getName(WatchFaceID id);

private:
    static CanvasGFX _gfx;
    static void drawModularUltra(const WatchTelemetry& d, bool aod);
    static void drawGarminTactical(const WatchTelemetry& d, bool aod);
    static void drawNothingDot(const WatchTelemetry& d, bool aod);
    static void drawCasioRetro(const WatchTelemetry& d, bool aod);
    static void drawAnalogChrono(const WatchTelemetry& d, bool aod);
    static void drawHand(int cx, int cy, float angleDeg, int length, int thickness, uint16_t color);
};
