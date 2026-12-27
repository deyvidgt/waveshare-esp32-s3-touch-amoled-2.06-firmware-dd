// src/system/AccessibilitySettings.cpp
#include "AccessibilitySettings.h"

Preferences AccessibilitySettings::_prefs;
AccessibilityConfig AccessibilitySettings::_config;

void AccessibilitySettings::init() {
    _prefs.begin("accessibility", false);
    _config.fontSize = (FontSizeMode)_prefs.getUChar("fontSize", (uint8_t)FontSizeMode::MEDIUM);
    _config.contrast = (ContrastMode)_prefs.getUChar("contrast", (uint8_t)ContrastMode::NORMAL);
    _config.simplifiedUI = _prefs.getBool("simplified", false);
    _config.reduceMotion = _prefs.getBool("redMotion", false);
}

void AccessibilitySettings::save() {
    _prefs.putUChar("fontSize", (uint8_t)_config.fontSize);
    _prefs.putUChar("contrast", (uint8_t)_config.contrast);
    _prefs.putBool("simplified", _config.simplifiedUI);
    _prefs.putBool("redMotion", _config.reduceMotion);
}

void AccessibilitySettings::resetAccessibility() {
    _config = AccessibilityConfig();
    save();
}

const AccessibilityConfig& AccessibilitySettings::get() {
    return _config;
}

void AccessibilitySettings::setFontSize(FontSizeMode size) {
    _config.fontSize = size;
    save();
}

void AccessibilitySettings::setContrast(ContrastMode contrast) {
    _config.contrast = contrast;
    save();
}

void AccessibilitySettings::setSimplifiedUI(bool simplified) {
    _config.simplifiedUI = simplified;
    save();
}

void AccessibilitySettings::setReduceMotion(bool reduce) {
    _config.reduceMotion = reduce;
    save();
}

uint8_t AccessibilitySettings::getFontScaleMultiplier() {
    switch (_config.fontSize) {
        case FontSizeMode::SMALL: return 1;
        case FontSizeMode::MEDIUM: return 2;
        case FontSizeMode::LARGE: return 3;
        default: return 2;
    }
}

uint16_t AccessibilitySettings::getAdjustedColor(uint16_t baseColor) {
    if (_config.contrast == ContrastMode::HIGH_CONTRAST) {
        // No modo de alto contraste, força branco puro para textos ou preto para fundos
        if (baseColor == 0xFFFF || baseColor > 0x8000) return 0xFFFF;
        if (baseColor == 0x0000) return 0x0000;
    }
    return baseColor;
}
