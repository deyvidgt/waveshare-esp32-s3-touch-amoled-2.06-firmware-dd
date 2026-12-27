#pragma once
#include <Arduino.h>

enum class WatchThemeID {
    APPLE_ULTRA_DARK = 0,
    GARMIN_TACTICAL,
    NOTHING_DOT,
    CYBERPUNK_NEON,
    CASIO_RETRO,
    COUNT
};

struct ThemePalette {
    const char* name;
    uint16_t bgPrimary;      // Fundo principal (0x0000 para AMOLED pure black)
    uint16_t bgCard;         // Fundo de cards/widgets
    uint16_t bgElevated;     // Modais e botões ativos
    uint16_t textPrimary;    // Texto principal
    uint16_t textSecondary;  // Texto secundário / legendas
    uint16_t accentPrimary;  // Cor de destaque principal
    uint16_t accentSecondary;// Cor secundária (anéis/gráficos)
    uint16_t success;
    uint16_t warning;
    uint16_t danger;
    uint8_t  cornerRadius;   // Raio de borda padrão (ex: 24px estilo Apple, 6px estilo Garmin)
};

class ThemeManager {
public:
    static void init();
    static void setTheme(WatchThemeID id);
    static void nextTheme();
    static WatchThemeID getCurrentThemeID();
    static const ThemePalette& getPalette();
    static uint16_t color565(uint8_t r, uint8_t g, uint8_t b);
    static uint16_t blend565(uint16_t c1, uint16_t c2, uint8_t alpha);

private:
    static WatchThemeID _currentId;
    static const ThemePalette _palettes[(int)WatchThemeID::COUNT];
};
