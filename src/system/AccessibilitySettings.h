// src/system/AccessibilitySettings.h
#pragma once
#include <Arduino.h>
#include <Preferences.h>

enum class FontSizeMode : uint8_t {
    SMALL = 0,
    MEDIUM,
    LARGE
};

enum class ContrastMode : uint8_t {
    NORMAL = 0,
    HIGH_CONTRAST
};

struct AccessibilityConfig {
    FontSizeMode fontSize = FontSizeMode::MEDIUM;
    ContrastMode contrast = ContrastMode::NORMAL;
    bool simplifiedUI = false;
    bool reduceMotion = false;
};

class AccessibilitySettings {
public:
    static void init();
    static void save();
    static void resetAccessibility();
    static const AccessibilityConfig& get();
    static void setFontSize(FontSizeMode size);
    static void setContrast(ContrastMode contrast);
    static void setSimplifiedUI(bool simplified);
    static void setReduceMotion(bool reduce);

    // Auxiliares de escala para fontes e tamanhos
    static uint8_t getFontScaleMultiplier();
    static uint16_t getAdjustedColor(uint16_t baseColor);

private:
    static Preferences _prefs;
    static AccessibilityConfig _config;
};
