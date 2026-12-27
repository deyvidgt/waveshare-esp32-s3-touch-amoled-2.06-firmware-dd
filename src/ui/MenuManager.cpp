#include "MenuManager.h"
#include "AnimationManager.h"
#include <math.h>

CanvasGFX MenuManager::_gfx;
LauncherStyle MenuManager::_style = LauncherStyle::HONEYCOMB;
float MenuManager::_scrollX = 0.0f;
float MenuManager::_scrollY = 0.0f;
AppID MenuManager::_selectedApp = AppID::CLOCK;

const AppEntry MenuManager::_apps[(int)AppID::COUNT] = {
    { AppID::CLOCK,      "Relogio",    0xFD20, 'T' },
    { AppID::ACTIVITY,   "Saude",      0x2FE8, 'H' },
    { AppID::WEATHER,    "Tempo",      0x07FF, 'W' },
    { AppID::MUSIC,      "Musica",     0xF81F, 'M' },
    { AppID::VOICE_REC,  "Voz",        0xF800, 'V' },
    { AppID::CALCULATOR, "Calc",       0x8C71, 'C' },
    { AppID::TORCH,      "Lanterna",   0xFFFF, 'L' },
    { AppID::COMPASS,    "Bussola",    0x07E0, 'N' },
    { AppID::GAME_2048,  "2048",       0xFFE0, '2' },
    { AppID::TAMAGOTCHI, "Pet",        0xF986, 'P' },
    { AppID::TILT_MAZE,  "Labirinto",  0x05BF, 'G' },
    { AppID::SIMON_SAYS, "Simon",      0xA11F, 'S' },
    { AppID::SETTINGS,   "Ajustes",    0x4A69, 'A' },
};

void MenuManager::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _scrollX = 0.0f;
    _scrollY = 0.0f;
}

void MenuManager::setStyle(LauncherStyle style) {
    if ((int)style >= 0 && (int)style < (int)LauncherStyle::COUNT) {
        _style = style;
        _scrollX = 0.0f;
        _scrollY = 0.0f;
    }
}

LauncherStyle MenuManager::getStyle() { return _style; }

void MenuManager::nextStyle() {
    setStyle((LauncherStyle)(((int)_style + 1) % (int)LauncherStyle::COUNT));
}

void MenuManager::onTouchDrag(int16_t dx, int16_t dy) {
    if (_style == LauncherStyle::HONEYCOMB) {
        _scrollX = constrain(_scrollX + dx, -180.0f, 180.0f);
        _scrollY = constrain(_scrollY + dy, -220.0f, 220.0f);
    } else if (_style == LauncherStyle::GRID_3X3) {
        _scrollX = constrain(_scrollX + dx, -410.0f, 0.0f);
    } else {
        _scrollY = constrain(_scrollY + dy, -520.0f, 0.0f);
    }
}

AppID MenuManager::onTouchTap(int16_t x, int16_t y) {
    // Barra superior discreta para alternar estilo de menu
    if (y < 46 && x > _gfx.width - 130) {
        nextStyle();
        return _selectedApp;
    }

    if (_style == LauncherStyle::GRID_3X3) {
        int page = (int)(- _scrollX / _gfx.width + 0.5f);
        int col = x / 136;
        int row = (y - 65) / 135;
        if (col >= 0 && col < 3 && row >= 0 && row < 3) {
            int idx = page * 9 + row * 3 + col;
            if (idx < (int)AppID::COUNT) {
                _selectedApp = _apps[idx].id;
            }
        }
    } else if (_style == LauncherStyle::LIST_SCROLL) {
        int idx = (int)((y - 60 - _scrollY) / 76);
        if (idx >= 0 && idx < (int)AppID::COUNT) {
            _selectedApp = _apps[idx].id;
        }
    } else {
        // Colmeia: encontra o ícone mais próximo do toque
        const int spacingX = 118;
        const int spacingY = 104;
        int bestIdx = 0;
        float bestDist = 1e9f;
        for (int i = 0; i < (int)AppID::COUNT; i++) {
            int row = i / 3;
            int col = i % 3;
            float cx = (_gfx.width * 0.5f) + (col - 1) * spacingX + ((row % 2) ? 34.0f : -24.0f) + _scrollX;
            float cy = 125.0f + row * spacingY + _scrollY;
            float d = hypotf(x - cx, y - cy);
            if (d < bestDist) {
                bestDist = d;
                bestIdx = i;
            }
        }
        if (bestDist < 65.0f) {
            _selectedApp = _apps[bestIdx].id;
        }
    }
    return _selectedApp;
}

void MenuManager::update() {
    AnimationManager::update();
}

void MenuManager::drawAppBadge(int cx, int cy, int radius, const AppEntry& app, bool showLabel) {
    if (radius < 8) return;
    const auto& p = ThemeManager::getPalette();

    if (_gfx.fillCircle) _gfx.fillCircle(cx, cy, radius, app.badgeColor);
    if (_gfx.drawCircle) _gfx.drawCircle(cx, cy, radius, p.textPrimary);

    char glyphStr[2] = { app.glyph, '\0' };
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(cx, cy - 8, glyphStr, 0x0000, radius > 34 ? 3 : 2);
        if (showLabel && radius > 28) {
            _gfx.drawTextCentered(cx, cy + radius + 6, app.name, p.textSecondary, 1);
        }
    }
}

void MenuManager::drawHoneycomb() {
    const int spacingX = 118;
    const int spacingY = 104;
    const float centerX = _gfx.width * 0.5f;
    const float centerY = _gfx.height * 0.5f;

    for (int i = 0; i < (int)AppID::COUNT; i++) {
        int row = i / 3;
        int col = i % 3;
        float cx = centerX + (col - 1) * spacingX + ((row % 2) ? 34.0f : -24.0f) + _scrollX;
        float cy = 125.0f + row * spacingY + _scrollY;

        float dist = hypotf(cx - centerX, cy - centerY);
        float scale = 1.0f - (dist / 320.0f);
        scale = constrain(scale, 0.35f, 1.0f);
        int radius = (int)(44.0f * scale);

        if (cx < -radius || cx > _gfx.width + radius || cy < -radius || cy > _gfx.height + radius) {
            continue;
        }
        drawAppBadge((int)cx, (int)cy, radius, _apps[i], scale > 0.78f);
    }
}

void MenuManager::drawGrid() {
    const auto& p = ThemeManager::getPalette();
    int pageOffset = (int)_scrollX;

    for (int i = 0; i < (int)AppID::COUNT; i++) {
        int page = i / 9;
        int rem = i % 9;
        int col = rem % 3;
        int row = rem / 3;

        int cx = page * _gfx.width + col * 136 + 68 + pageOffset;
        int cy = 120 + row * 135;

        if (cx < -60 || cx > _gfx.width + 60) continue;
        drawAppBadge(cx, cy, 38, _apps[i], true);
    }

    // Indicador de páginas
    for (int pg = 0; pg < 2; pg++) {
        int dotX = _gfx.width / 2 - 14 + pg * 28;
        uint16_t col = (abs(pageOffset) < 205 ? 0 : 1) == pg ? p.accentPrimary : p.textSecondary;
        if (_gfx.fillCircle) _gfx.fillCircle(dotX, _gfx.height - 20, 5, col);
    }
}

void MenuManager::drawList() {
    const auto& p = ThemeManager::getPalette();
    int yStart = 62 + (int)_scrollY;

    for (int i = 0; i < (int)AppID::COUNT; i++) {
        int y = yStart + i * 76;
        if (y < -70 || y > _gfx.height + 20) continue;

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(16, y, _gfx.width - 32, 64, p.cornerRadius, p.bgCard);
        }
        drawAppBadge(52, y + 32, 22, _apps[i], false);
        if (_gfx.drawTextLeft) {
            _gfx.drawTextLeft(88, y + 22, _apps[i].name, p.textPrimary, 2);
        }
    }
}

void MenuManager::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    switch (_style) {
        case LauncherStyle::HONEYCOMB: drawHoneycomb(); break;
        case LauncherStyle::GRID_3X3:  drawGrid();      break;
        case LauncherStyle::LIST_SCROLL: drawList();    break;
        default: drawHoneycomb(); break;
    }

    // Cabeçalho de modo
    const char* modeLabel = (_style == LauncherStyle::HONEYCOMB) ? "COLMEIA" :
                            (_style == LauncherStyle::GRID_3X3)  ? "GRELHA"  : "LISTA";
    if (_gfx.fillRoundRect) _gfx.fillRoundRect(_gfx.width - 124, 10, 112, 30, 12, p.bgElevated);
    if (_gfx.drawTextCentered) _gfx.drawTextCentered(_gfx.width - 68, 17, modeLabel, p.accentPrimary, 1);
}
