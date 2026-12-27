// src/ui/AlwaysOnDisplay.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

struct AodConfig {
    bool enabled = true;
    uint8_t brightness = 15; // Brilho reduzido (0-100)
    uint32_t timeoutSeconds = 15; // Tempo ocioso antes de entrar no AOD
    bool nightMode = false;       // Desativar em horários específicos
    uint8_t startNightHour = 22;
    uint8_t endNightHour = 6;
};

class AlwaysOnDisplay {
public:
    static void init(const CanvasGFX& gfx);
    static void update(bool isTouched, bool isMoving);
    static void draw(const struct WatchTelemetry& telemetry);
    static bool isActive();
    static void forceActive(bool active);
    static const AodConfig& getConfig();
    static void saveConfig(const AodConfig& config);
    static void applyPixelShift(int& x, int& y);

private:
    static CanvasGFX _gfx;
    static AodConfig _config;
    static Preferences _prefs;
    static bool _active;
    static uint32_t _lastActivityMs;
    static uint32_t _lastPixelShiftMs;
    static int _shiftX, _shiftY;
};
