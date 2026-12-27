#include "WatchFaceStudio.h"
#include "ThemeManager.h"

CanvasGFX WatchFaceStudio::_gfx;
WatchFaceID WatchFaceStudio::_selected = WatchFaceID::MODULAR_ULTRA;
bool WatchFaceStudio::_aodEnabled = true;

void WatchFaceStudio::init(const CanvasGFX& gfx, WatchFaceID initialFace) {
    _gfx = gfx;
    _selected = initialFace;
}

void WatchFaceStudio::nextFace() {
    _selected = (WatchFaceID)(((int)_selected + 1) % (int)WatchFaceID::COUNT);
}

void WatchFaceStudio::prevFace() {
    int prev = (int)_selected - 1;
    if (prev < 0) prev = (int)WatchFaceID::COUNT - 1;
    _selected = (WatchFaceID)prev;
}

WatchFaceID WatchFaceStudio::getSelectedFace() { return _selected; }
void WatchFaceStudio::setAodEnabled(bool enabled) { _aodEnabled = enabled; }
bool WatchFaceStudio::isAodEnabled() { return _aodEnabled; }

void WatchFaceStudio::onTap(int16_t x, int16_t y) {
    if (y > 410 && x < 130) prevFace();
    else if (y > 410 && x > 280) nextFace();
    else if (y > 410) _aodEnabled = !_aodEnabled;
    else if (y < 68 && x > 260) ThemeManager::nextTheme();
}

void WatchFaceStudio::draw(const WatchTelemetry& telemetry) {
    WatchFaces::draw(_selected, telemetry, false);

    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(16, 12, 378, 48, 14, p.bgElevated);
        _gfx.fillRoundRect(16, 424, 96, 58, 14, p.bgCard);
        _gfx.fillRoundRect(126, 424, 158, 58, 14, _aodEnabled ? p.accentPrimary : p.bgCard);
        _gfx.fillRoundRect(298, 424, 96, 58, 14, p.bgCard);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 28, WatchFaces::getName(_selected), p.textPrimary, 2);
        _gfx.drawTextCentered(64, 445, "<", p.textPrimary, 2);
        _gfx.drawTextCentered(205, 445, _aodEnabled ? "AOD: ON" : "AOD: OFF", _aodEnabled ? 0x0000 : p.textPrimary, 2);
        _gfx.drawTextCentered(346, 445, ">", p.textPrimary, 2);
    }
}
