#pragma once
#include <Arduino.h>
#include "ThemeManager.h"

enum class LauncherStyle {
    HONEYCOMB = 0, // Estilo Apple Watch (colmeia com escala radial)
    GRID_3X3,      // Estilo Galaxy Watch (grelha com paginação)
    LIST_SCROLL,   // Estilo WearOS (lista vertical)
    COUNT
};

enum class AppID {
    CLOCK = 0,
    ACTIVITY,
    WEATHER,
    MUSIC,
    VOICE_REC,
    CALCULATOR,
    TORCH,
    COMPASS,
    GAME_2048,
    TAMAGOTCHI,
    TILT_MAZE,
    SIMON_SAYS,
    SETTINGS,
    COUNT
};

struct AppEntry {
    AppID id;
    const char* name;
    uint16_t badgeColor;
    char glyph; // Carácter/ícone simples para desenho vetorial rápido
};

// Contrato mínimo do driver gráfico esperado pelo MenuManager
struct CanvasGFX {
    int width = 410;
    int height = 502;
    void (*fillRect)(int x, int y, int w, int h, uint16_t color) = nullptr;
    void (*fillRoundRect)(int x, int y, int w, int h, int r, uint16_t color) = nullptr;
    void (*fillCircle)(int x, int y, int r, uint16_t color) = nullptr;
    void (*drawCircle)(int x, int y, int r, uint16_t color) = nullptr;
    void (*drawTextCentered)(int x, int y, const char* text, uint16_t color, uint8_t size) = nullptr;
    void (*drawTextLeft)(int x, int y, const char* text, uint16_t color, uint8_t size) = nullptr;
};

class MenuManager {
public:
    static void init(const CanvasGFX& gfx);
    static void setStyle(LauncherStyle style);
    static LauncherStyle getStyle();
    static void nextStyle();

    static void onTouchDrag(int16_t dx, int16_t dy);
    static AppID onTouchTap(int16_t x, int16_t y);
    static void update();
    static void draw();

private:
    static CanvasGFX _gfx;
    static LauncherStyle _style;
    static float _scrollX;
    static float _scrollY;
    static AppID _selectedApp;
    static const AppEntry _apps[(int)AppID::COUNT];

    static void drawHoneycomb();
    static void drawGrid();
    static void drawList();
    static void drawAppBadge(int cx, int cy, int radius, const AppEntry& app, bool showLabel);
};
