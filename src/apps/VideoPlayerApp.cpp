// src/apps/VideoPlayerApp.cpp
#include "VideoPlayerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX VideoPlayerApp::_gfx;
bool VideoPlayerApp::_isPlaying = false;

void VideoPlayerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _isPlaying = false;
}

void VideoPlayerApp::onTap(int16_t x, int16_t y) {
    if (y >= 150 && y <= 350) {
        _isPlaying = !_isPlaying;
        AudioManager::playEffect(SoundEffect::UI_TICK);
    }
}

void VideoPlayerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 30, "PLAYER DE VÍDEO", p.accentPrimary, 2);
    }

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(45, 90, 320, 240, 12, 0x0000);
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 200, _isPlaying ? "REPRODUZINDO..." : "PAUSADO", p.textPrimary, 2);
        _gfx.drawTextCentered(205, 380, "Toque para Play / Pause", p.textSecondary, 1);
    }
}
