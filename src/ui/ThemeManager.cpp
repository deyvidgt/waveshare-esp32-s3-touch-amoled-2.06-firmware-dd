#include "ThemeManager.h"

WatchThemeID ThemeManager::_currentId = WatchThemeID::APPLE_ULTRA_DARK;

const ThemePalette ThemeManager::_palettes[(int)WatchThemeID::COUNT] = {
    // 0: Apple Watch Ultra Dark
    {
        "Ultra Dark",
        0x0000, // Pure Black
        0x18E3, // Dark Gray Card (#1C1C1E)
        0x2965, // Elevated (#2C2C2E)
        0xFFFF, // White
        0x8C71, // Gray (#8E8E93)
        0xFD20, // Ultra Orange (#FF9F0A)
        0x07FF, // Cyan
        0x2FE8, // Green
        0xFFE0, // Yellow
        0xF986, // Red
        24
    },
    // 1: Garmin Fenix Tactical
    {
        "Garmin Tactical",
        0x0000,
        0x10A2,
        0x2124,
        0xFFFF,
        0x9CD3,
        0x07E0, // Tactical Green
        0x05BF, // Sky Blue
        0x07E0,
        0xFD20,
        0xF800,
        8
    },
    // 2: Nothing OS
    {
        "Nothing Dot",
        0x0000,
        0x18C3,
        0x3186,
        0xFFFF,
        0xAD55,
        0xF800, // Nothing Red
        0xFFFF, // Pure White accent
        0xFFFF,
        0xFD20,
        0xF800,
        28
    },
    // 3: Cyberpunk Neon
    {
        "Cyberpunk",
        0x0000,
        0x1044,
        0x2088,
        0x07FF, // Neon Cyan text
        0xB299, // Soft Purple
        0xF81F, // Hot Magenta
        0xFFE0, // Cyber Yellow
        0x07F3,
        0xFFE0,
        0xF80A,
        14
    },
    // 4: Casio Retro LCD
    {
        "Casio Retro",
        0x8D6E, // Classic LCD Olive/Gray
        0x7CEB,
        0x6C49,
        0x10A2, // Dark LCD segments
        0x31A5,
        0x10A2,
        0x02A0,
        0x10A2,
        0x6180,
        0x8000,
        4
    }
};

void ThemeManager::init() {
    _currentId = WatchThemeID::APPLE_ULTRA_DARK;
}

void ThemeManager::setTheme(WatchThemeID id) {
    if ((int)id >= 0 && (int)id < (int)WatchThemeID::COUNT) {
        _currentId = id;
    }
}

void ThemeManager::nextTheme() {
    int next = ((int)_currentId + 1) % (int)WatchThemeID::COUNT;
    _currentId = (WatchThemeID)next;
}

WatchThemeID ThemeManager::getCurrentThemeID() {
    return _currentId;
}

const ThemePalette& ThemeManager::getPalette() {
    return _palettes[(int)_currentId];
}

uint16_t ThemeManager::color565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

uint16_t ThemeManager::blend565(uint16_t c1, uint16_t c2, uint8_t alpha) {
    uint8_t r1 = (c1 >> 11) & 0x1F, g1 = (c1 >> 5) & 0x3F, b1 = c1 & 0x1F;
    uint8_t r2 = (c2 >> 11) & 0x1F, g2 = (c2 >> 5) & 0x3F, b2 = c2 & 0x1F;
    uint8_t inv = 255 - alpha;
    uint8_t r = (r1 * inv + r2 * alpha) / 255;
    uint8_t g = (g1 * inv + g2 * alpha) / 255;
    uint8_t b = (b1 * inv + b2 * alpha) / 255;
    return (r << 11) | (g << 5) | b;
}
