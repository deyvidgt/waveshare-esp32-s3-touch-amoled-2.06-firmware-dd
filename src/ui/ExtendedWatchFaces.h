// src/ui/ExtendedWatchFaces.h
#pragma once
#include <Arduino.h>
#include "WatchFaces.h"

enum class ExtendedFaceID {
    CLASSIC_ANALOG = 0,
    DIGITAL_PREMIUM,
    SPORTS_PRO,
    MINIMALIST,
    FUTURISTIC,
    ELEGANT,
    MILITARY_TACTICAL,
    DASHBOARD_INFO,
    NEON_MATRIX,
    SOLAR_RADIAL,
    COUNT
};

class ExtendedWatchFaces {
public:
    static void init(const CanvasGFX& gfx);
    static void draw(ExtendedFaceID id, const WatchTelemetry& telemetry, bool aod = false);
    static const char* getName(ExtendedFaceID id);
    static bool loadExternalResource(const char* filepath, uint16_t* targetBuffer, size_t maxBytes);

private:
    static CanvasGFX _gfx;
    static void drawClassicAnalog(const WatchTelemetry& d, bool aod);
    static void drawDigitalPremium(const WatchTelemetry& d, bool aod);
    static void drawSportsPro(const WatchTelemetry& d, bool aod);
    static void drawMinimalist(const WatchTelemetry& d, bool aod);
    static void drawFuturistic(const WatchTelemetry& d, bool aod);
    static void drawElegant(const WatchTelemetry& d, bool aod);
    static void drawMilitaryTactical(const WatchTelemetry& d, bool aod);
    static void drawDashboardInfo(const WatchTelemetry& d, bool aod);
    static void drawNeonMatrix(const WatchTelemetry& d, bool aod);
    static void drawSolarRadial(const WatchTelemetry& d, bool aod);
};
