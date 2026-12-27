// src/apps/GalleryApp.cpp
#include "GalleryApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX GalleryApp::_gfx;
int GalleryApp::_currentIndex = 0;
int GalleryApp::_totalImages = 3;

void GalleryApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _currentIndex = 0;
}

void GalleryApp::onTap(int16_t x, int16_t y) {
    if (x < 205) {
        _currentIndex = (_currentIndex - 1 + _totalImages) % _totalImages;
    } else {
        _currentIndex = (_currentIndex + 1) % _totalImages;
    }
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

void GalleryApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 30, "GALERIA DE IMAGENS", p.accentPrimary, 2);
    }

    // Placeholder for image view frame
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(45, 80, 320, 300, 16, p.bgCard);
    }

    char buf[32];
    snprintf(buf, sizeof(buf), "Imagem %d / %d", _currentIndex + 1, _totalImages);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 410, buf, p.textPrimary, 2);
        _gfx.drawTextCentered(205, 445, "[<] Toque esquerda/direita [>]", p.textSecondary, 1);
    }
}
