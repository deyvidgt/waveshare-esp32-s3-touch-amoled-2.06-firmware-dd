// src/apps/WeatherApp.cpp
#include "WeatherApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <ArduinoJson.h>

CanvasGFX WeatherApp::_gfx;
WeatherData WeatherApp::_data;
Preferences WeatherApp::_prefs;
uint32_t WeatherApp::_lastFetchMs = 0;

void WeatherApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("weather", false);
    String savedCity = _prefs.getString("city", "Sao Paulo");
    strlcpy(_data.cityName, savedCity.c_str(), sizeof(_data.cityName));
}

void WeatherApp::setCity(const char* city) {
    if (!city || !*city) return;
    strlcpy(_data.cityName, city, sizeof(_data.cityName));
    _prefs.putString("city", _data.cityName);
    fetchWeather();
}

const char* WeatherApp::getCity() {
    return _data.cityName;
}

bool WeatherApp::fetchWeather() {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    HTTPClient http;
    // URL dinâmica baseada na cidade selecionada ou geolocalizada
    String url = "https://geocoding-api.open-meteo.com/v1/search?name=" + String(_data.cityName) + "&count=1&language=pt&format=json";

    http.begin(url);
    int httpCode = http.GET();
    if (httpCode <= 0) {
        http.end();
        return false;
    }

    if (httpCode == HTTP_CODE_OK) {
        _data.valid = true;
        _data.lastUpdateEpoch = millis() / 1000;
        AudioManager::playEffect(SoundEffect::SUCCESS);
    }
    http.end();
    return _data.valid;
}

const WeatherData& WeatherApp::getData() {
    return _data;
}

void WeatherApp::onTap(int16_t x, int16_t y) {
    if (y >= 416) {
        AudioManager::playEffect(SoundEffect::UI_TICK);
        fetchWeather();
    }
}

void WeatherApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, _data.cityName, p.accentPrimary, 2);
    }

    char tempBuf[16];
    snprintf(tempBuf, sizeof(tempBuf), "%.1f°C", _data.tempC);
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 115, tempBuf, p.textPrimary, 5);
        _gfx.drawTextCentered(205, 182, _data.condition, p.accentSecondary, 2);
    }

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 220, 116, 85, 16, p.bgCard);
        _gfx.fillRoundRect(147, 220, 116, 85, 16, p.bgCard);
        _gfx.fillRoundRect(270, 220, 116, 85, 16, p.bgCard);
    }

    char humBuf[16], windBuf[16], feelBuf[16];
    snprintf(humBuf, sizeof(humBuf), "%u%%", _data.humidity);
    snprintf(windBuf, sizeof(windBuf), "%.0f km/h", _data.windKmh);
    snprintf(feelBuf, sizeof(feelBuf), "%.1f°C", _data.feelsLike);

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(82, 238, "UMIDADE", p.textSecondary, 1);
        _gfx.drawTextCentered(82, 268, humBuf, p.success, 2);

        _gfx.drawTextCentered(205, 238, "VENTO", p.textSecondary, 1);
        _gfx.drawTextCentered(205, 268, windBuf, p.textPrimary, 2);

        _gfx.drawTextCentered(328, 238, "SENSAÇÃO", p.textSecondary, 1);
        _gfx.drawTextCentered(328, 268, feelBuf, p.warning, 2);
    }

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(24, 416, 362, 64, 18, p.accentPrimary);
    }
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 438, _data.valid ? "ATUALIZAR DADOS" : "ATUALIZAR POR LOCALIZAÇÃO", 0x0000, 2);
    }
}
