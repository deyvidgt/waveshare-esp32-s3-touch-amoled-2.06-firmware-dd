// src/apps/DrawPanelApp.cpp
#include "DrawPanelApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX DrawPanelApp::_gfx;
uint16_t DrawPanelApp::_currentColor = 0xF800; // Red default
bool DrawPanelApp::_drawing = false;
int16_t DrawPanelApp::_lastX = -1, DrawPanelApp::_lastY = -1;

void DrawPanelApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _drawing = false;
    _lastX = -1;
    _lastY = -1;
}

void DrawPanelApp::onTap(int16_t x, int16_t y) {
    // Palette selector at bottom (y > 440)
    if (y > 440) {
        if (x < 80) _currentColor = 0xF800;      // Red
        else if (x < 160) _currentColor = 0x07E0; // Green
        else if (x < 240) _currentColor = 0x001F; // Blue
        else if (x < 320) _currentColor = 0xFFE0; // Yellow
        else {
            // Clear screen button
            if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, 440, 0x0000);
        }
        AudioManager::playEffect(SoundEffect::UI_TICK);
        _drawing = false;
        return;
    }
    _drawing = true;
    _lastX = x;
    _lastY = y;
}

void DrawPanelApp::onDrag(int16_t x, int16_t y) {
    if (!_drawing || y > 440) return;
    if (_lastX >= 0 && _lastY >= 0 && _gfx.fillRect) {
        // Draw line/dots
        _gfx.fillRect(x - 2, y - 2, 4, 4, _currentColor);
    }
    _lastX = x;
    _lastY = y;
}

void DrawPanelApp::draw() {
    // Header/Palette buttons bar at bottom
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) {
        _gfx.fillRect(0, 440, 82, 62, 0xF800);
        _gfx.fillRect(82, 440, 82, 62, 0x07E0);
        _gfx.fillRect(164, 440, 82, 62, 0x001F);
        _gfx.fillRect(246, 440, 82, 62, 0xFFE0);
        _gfx.fillRect(328, 440, 82, 62, p.danger);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(369, 465, "CLS", 0xFFFF, 1);
    }
}
