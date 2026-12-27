#include "WatchFaces.h"
#include "ThemeManager.h"
#include <math.h>

CanvasGFX WatchFaces::_gfx;

void WatchFaces::init(const CanvasGFX& gfx) {
    _gfx = gfx;
}

const char* WatchFaces::getName(WatchFaceID id) {
    switch (id) {
        case WatchFaceID::MODULAR_ULTRA:  return "Modular Ultra";
        case WatchFaceID::GARMIN_TACTICAL:return "Garmin Tactical";
        case WatchFaceID::NOTHING_DOT:    return "Nothing Dot";
        case WatchFaceID::CASIO_RETRO:    return "Casio Retro";
        case WatchFaceID::ANALOG_CHRONO:  return "Cronografo Luxo";
        default: return "Mostrador";
    }
}

void WatchFaces::drawHand(int cx, int cy, float angleDeg, int length, int thickness, uint16_t color) {
    float rad = (angleDeg - 90.0f) * DEG_TO_RAD;
    int steps = max(1, length);
    for (int r = 0; r <= steps; r += 2) {
        int x = cx + (int)(cosf(rad) * r);
        int y = cy + (int)(sinf(rad) * r);
        if (_gfx.fillCircle) _gfx.fillCircle(x, y, max(1, thickness / 2), color);
    }
}

void WatchFaces::draw(WatchFaceID id, const WatchTelemetry& data, bool aodMode) {
    switch (id) {
        case WatchFaceID::MODULAR_ULTRA:   drawModularUltra(data, aodMode); break;
        case WatchFaceID::GARMIN_TACTICAL: drawGarminTactical(data, aodMode); break;
        case WatchFaceID::NOTHING_DOT:     drawNothingDot(data, aodMode); break;
        case WatchFaceID::CASIO_RETRO:     drawCasioRetro(data, aodMode); break;
        case WatchFaceID::ANALOG_CHRONO:   drawAnalogChrono(data, aodMode); break;
        default: drawModularUltra(data, aodMode); break;
    }
}

void WatchFaces::drawModularUltra(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    char timeBuf[8];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 118, timeBuf, aod ? p.accentPrimary : p.textPrimary, 5);
    }
    if (aod) return;

    char batBuf[16], stepBuf[20], tempBuf[12];
    snprintf(batBuf, sizeof(batBuf), "BAT %d%%", d.batteryPct);
    snprintf(stepBuf, sizeof(stepBuf), "%lu PASSOS", (unsigned long)d.steps);
    snprintf(tempBuf, sizeof(tempBuf), "%dC", d.tempC);

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 24, 172, 66, 18, p.bgCard);
        _gfx.fillRoundRect(214, 24, 172, 66, 18, p.bgCard);
        _gfx.fillRoundRect(24, 250, 362, 115, 22, p.bgCard);
        _gfx.fillRoundRect(24, 384, 362, 86, 22, p.accentPrimary);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(110, 48, batBuf, p.success, 2);
        _gfx.drawTextCentered(300, 48, d.bleConnected ? "BLE ON" : "OFFLINE", p.accentSecondary, 2);
        _gfx.drawTextCentered(205, 294, stepBuf, p.textPrimary, 3);
        _gfx.drawTextCentered(205, 416, tempBuf, 0x0000, 3);
    }
}

void WatchFaces::drawGarminTactical(const WatchTelemetry& d, bool aod) {
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    uint16_t tactical = aod ? 0x0320 : 0x07E0;

    char timeBuf[12];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d", d.hour, d.minute, d.second);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 195, timeBuf, tactical, 4);
    }
    if (aod) return;

    if (_gfx.drawCircle) {
        _gfx.drawCircle(205, 251, 195, tactical);
        _gfx.drawCircle(205, 251, 188, 0x10A2);
    }
    char meta[32];
    snprintf(meta, sizeof(meta), "%s %02d/%02d | %d%%", d.weekday, d.day, d.month, d.batteryPct);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 62, meta, 0xFFFF, 2);
        _gfx.drawTextCentered(205, 360, "TAC-NAV READY", tactical, 2);
    }
}

void WatchFaces::drawNothingDot(const WatchTelemetry& d, bool aod) {
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    // Grelha de pontos estilo Nothing OS
    if (!aod && _gfx.fillCircle) {
        for (int y = 24; y < 480; y += 22) {
            for (int x = 22; x < 395; x += 22) {
                _gfx.fillCircle(x, y, 1, 0x2124);
            }
        }
    }

    char timeBuf[8];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 185, timeBuf, 0xFFFF, 5);
    }
    if (_gfx.fillCircle) {
        _gfx.fillCircle(358, 72, 14, 0xF800); // Ponto vermelho característico
    }
}

void WatchFaces::drawCasioRetro(const WatchTelemetry& d, bool aod) {
    uint16_t bg = aod ? 0x0000 : 0x8D6E;
    uint16_t ink = aod ? 0x07E0 : 0x10A2;
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, bg);
    if (_gfx.fillRoundRect) _gfx.fillRoundRect(22, 64, 366, 374, 10, bg);

    char hm[8], sec[8];
    snprintf(hm, sizeof(hm), "%02d:%02d", d.hour, d.minute);
    snprintf(sec, sizeof(sec), "%02d", d.second);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(185, 190, hm, ink, 5);
        _gfx.drawTextCentered(345, 224, sec, ink, 3);
        if (!aod) _gfx.drawTextCentered(205, 110, "CASIO-QSPI // 2.06", ink, 2);
    }
}

void WatchFaces::drawAnalogChrono(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    const int cx = 205, cy = 251;
    for (int i = 0; i < 12; i++) {
        float ang = i * 30.0f * DEG_TO_RAD;
        int mx = cx + (int)(cosf(ang) * 182);
        int my = cy + (int)(sinf(ang) * 182);
        if (_gfx.fillCircle) _gfx.fillCircle(mx, my, (i % 3 == 0) ? 7 : 3, p.textPrimary);
    }

    float hourAngle = (d.hour % 12) * 30.0f + d.minute * 0.5f;
    float minAngle  = d.minute * 6.0f + d.second * 0.1f;
    float secAngle  = d.second * 6.0f;

    drawHand(cx, cy, hourAngle, 105, 9, p.textPrimary);
    drawHand(cx, cy, minAngle, 152, 6, p.accentSecondary);
    if (!aod) {
        drawHand(cx, cy, secAngle, 168, 3, p.accentPrimary);
        if (_gfx.fillCircle) _gfx.fillCircle(cx, cy, 8, p.accentPrimary);
    }
}
