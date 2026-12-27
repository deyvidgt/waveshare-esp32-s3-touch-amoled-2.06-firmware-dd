// src/ui/ExtendedWatchFaces.cpp
#include "ExtendedWatchFaces.h"
#include "ThemeManager.h"
#include <SD.h>
#include <math.h>

CanvasGFX ExtendedWatchFaces::_gfx;

void ExtendedWatchFaces::init(const CanvasGFX& gfx) {
    _gfx = gfx;
}

const char* ExtendedWatchFaces::getName(ExtendedFaceID id) {
    switch (id) {
        case ExtendedFaceID::CLASSIC_ANALOG:    return "Classico Analogico";
        case ExtendedFaceID::DIGITAL_PREMIUM:   return "Digital Premium";
        case ExtendedFaceID::SPORTS_PRO:        return "Esportivo Pro";
        case ExtendedFaceID::MINIMALIST:        return "Minimalista";
        case ExtendedFaceID::FUTURISTIC:        return "Futurista";
        case ExtendedFaceID::ELEGANT:           return "Elegante";
        case ExtendedFaceID::MILITARY_TACTICAL: return "Militar Tatico";
        case ExtendedFaceID::DASHBOARD_INFO:    return "Dashboard Info";
        case ExtendedFaceID::NEON_MATRIX:       return "Neon Matrix";
        case ExtendedFaceID::SOLAR_RADIAL:      return "Solar Radial";
        default: return "Mostrador Premium";
    }
}

bool ExtendedWatchFaces::loadExternalResource(const char* filepath, uint16_t* targetBuffer, size_t maxBytes) {
    if (!SD.exists(filepath)) return false;
    File file = SD.open(filepath, FILE_READ);
    if (!file) return false;

    size_t fileSize = file.size();
    if (fileSize > maxBytes) {
        file.close();
        return false; // Excede limite seguro de RAM/PSRAM
    }

    size_t bytesRead = file.read((uint8_t*)targetBuffer, fileSize);
    file.close();
    return (bytesRead == fileSize);
}

void ExtendedWatchFaces::draw(ExtendedFaceID id, const WatchTelemetry& telemetry, bool aod) {
    switch (id) {
        case ExtendedFaceID::CLASSIC_ANALOG:    drawClassicAnalog(telemetry, aod); break;
        case ExtendedFaceID::DIGITAL_PREMIUM:   drawDigitalPremium(telemetry, aod); break;
        case ExtendedFaceID::SPORTS_PRO:        drawSportsPro(telemetry, aod); break;
        case ExtendedFaceID::MINIMALIST:        drawMinimalist(telemetry, aod); break;
        case ExtendedFaceID::FUTURISTIC:        drawFuturistic(telemetry, aod); break;
        case ExtendedFaceID::ELEGANT:           drawElegant(telemetry, aod); break;
        case ExtendedFaceID::MILITARY_TACTICAL: drawMilitaryTactical(telemetry, aod); break;
        case ExtendedFaceID::DASHBOARD_INFO:    drawDashboardInfo(telemetry, aod); break;
        case ExtendedFaceID::NEON_MATRIX:       drawNeonMatrix(telemetry, aod); break;
        case ExtendedFaceID::SOLAR_RADIAL:      drawSolarRadial(telemetry, aod); break;
        default: drawClassicAnalog(telemetry, aod); break;
    }
}

void ExtendedWatchFaces::drawClassicAnalog(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    int cx = 205, cy = 251;
    if (_gfx.drawCircle) _gfx.drawCircle(cx, cy, 190, p.textPrimary);

    for (int i = 0; i < 12; i++) {
        float ang = i * 30.0f * DEG_TO_RAD;
        int x1 = cx + (int)(cosf(ang) * 174);
        int y1 = cy + (int)(sinf(ang) * 174);
        int x2 = cx + (int)(cosf(ang) * 188);
        int y2 = cy + (int)(sinf(ang) * 188);
        if (_gfx.fillCircle) _gfx.fillCircle(x1, y1, (i % 3 == 0) ? 5 : 2, p.accentPrimary);
    }
    if (aod) return;

    // Ponteiros simulados
    float hAng = (d.hour % 12) * 30.0f + d.minute * 0.5f;
    float mAng = d.minute * 6.0f;
    if (_gfx.fillCircle) {
        _gfx.fillCircle(cx + (int)(cosf((hAng - 90) * DEG_TO_RAD) * 90), cy + (int)(sinf((hAng - 90) * DEG_TO_RAD) * 90), 6, p.textPrimary);
        _gfx.fillCircle(cx + (int)(cosf((mAng - 90) * DEG_TO_RAD) * 130), cy + (int)(sinf((mAng - 90) * DEG_TO_RAD) * 130), 4, p.accentSecondary);
        _gfx.fillCircle(cx, cy, 8, p.accentPrimary);
    }
}

void ExtendedWatchFaces::drawDigitalPremium(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    char buf[12];
    snprintf(buf, sizeof(buf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 190, buf, aod ? p.accentPrimary : 0xFFFF, 6);
    }
    if (aod) return;

    char sub[32];
    snprintf(sub, sizeof(sub), "%s %02d/%02d  BAT %d%%", d.weekday, d.day, d.month, d.batteryPct);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 275, sub, p.accentSecondary, 2);
    }
}

void ExtendedWatchFaces::drawSportsPro(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    if (aod) { drawDigitalPremium(d, true); return; }

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 24, 362, 120, 24, p.bgCard);
        _gfx.fillRoundRect(24, 156, 172, 140, 20, p.bgCard);
        _gfx.fillRoundRect(214, 156, 172, 140, 20, p.bgCard);
        _gfx.fillRoundRect(24, 308, 362, 110, 20, p.accentPrimary);
    }

    char timeStr[8];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 55, timeStr, p.success, 5);
        _gfx.drawTextCentered(110, 195, "PASSOS", p.textSecondary, 1);
        char sBuf[16]; snprintf(sBuf, sizeof(sBuf), "%lu", (unsigned long)d.steps);
        _gfx.drawTextCentered(110, 230, sBuf, p.textPrimary, 2);

        _gfx.drawTextCentered(300, 195, "BATERIA", p.textSecondary, 1);
        char bBuf[16]; snprintf(bBuf, sizeof(bBuf), "%d%%", d.batteryPct);
        _gfx.drawTextCentered(300, 230, bBuf, p.warning, 2);

        _gfx.drawTextCentered(205, 348, "MODO ESPORTE ATIVO", 0x0000, 2);
    }
}

void ExtendedWatchFaces::drawMinimalist(const WatchTelemetry& d, bool aod) {
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    char buf[8];
    snprintf(buf, sizeof(buf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 230, buf, aod ? 0x4208 : 0xFFFF, 5);
    }
}

void ExtendedWatchFaces::drawFuturistic(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    if (aod) { drawDigitalPremium(d, true); return; }

    if (_gfx.drawCircle) {
        _gfx.drawCircle(205, 251, 180, p.accentPrimary);
        _gfx.drawCircle(205, 251, 160, p.accentSecondary);
    }
    char buf[8];
    snprintf(buf, sizeof(buf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 235, buf, p.textPrimary, 5);
        _gfx.drawTextCentered(205, 310, "CYBER-OS v2", p.success, 1);
    }
}

void ExtendedWatchFaces::drawElegant(const WatchTelemetry& d, bool aod) {
    drawClassicAnalog(d, aod);
}

void ExtendedWatchFaces::drawMilitaryTactical(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    uint16_t col = aod ? 0x0320 : 0x07E0;

    char buf[12];
    snprintf(buf, sizeof(buf), "%02d:%02d:%02d", d.hour, d.minute, d.second);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 220, buf, col, 4);
        if (!aod) _gfx.drawTextCentered(205, 290, "ZULU TIME / SEC-OPS", p.textSecondary, 1);
    }
}

void ExtendedWatchFaces::drawDashboardInfo(const WatchTelemetry& d, bool aod) {
    drawSportsPro(d, aod);
}

void ExtendedWatchFaces::drawNeonMatrix(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);
    if (aod) { drawDigitalPremium(d, true); return; }

    char buf[12];
    snprintf(buf, sizeof(buf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 210, buf, 0x07E0, 6); // Verde Matrix
        _gfx.drawTextCentered(205, 290, "SYSTEM ONLINE // SECURE", 0x07E0, 1);
        char stats[32];
        snprintf(stats, sizeof(stats), "BAT: %d%%  PAS: %lu", d.batteryPct, (unsigned long)d.steps);
        _gfx.drawTextCentered(205, 330, stats, p.accentSecondary, 1);
    }
}

void ExtendedWatchFaces::drawSolarRadial(const WatchTelemetry& d, bool aod) {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000);

    int cx = 205, cy = 251;
    if (_gfx.drawCircle) {
        _gfx.drawCircle(cx, cy, 170, p.accentPrimary);
        _gfx.drawCircle(cx, cy, 140, p.accentSecondary);
    }

    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d", d.hour, d.minute);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(cx, cy - 20, buf, p.textPrimary, 5);
        snprintf(buf, sizeof(buf), "%s, %02d/%02d", d.weekday, d.day, d.month);
        _gfx.drawTextCentered(cx, cy + 35, buf, p.accentPrimary, 2);
    }
    if (aod) return;
}
