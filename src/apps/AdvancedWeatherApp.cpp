// src/apps/AdvancedWeatherApp.cpp
#include "AdvancedWeatherApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include <WiFi.h>
#include <HTTPClient.h>

CanvasGFX AdvancedWeatherApp::_gfx;
AdvancedWeatherData AdvancedWeatherApp::_data;
Preferences AdvancedWeatherApp::_prefs;
int AdvancedWeatherApp::_currentTab = 0;
uint32_t AdvancedWeatherApp::_lastFetchMs = 0;

void AdvancedWeatherApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("adv_weather", false);
    String savedCity = _prefs.getString("city", "Frutal");
    strlcpy(_data.cityName, savedCity.c_str(), sizeof(_data.cityName));
    _currentTab = 0;
}

void AdvancedWeatherApp::setCity(const char* city) {
    if (!city || !*city) return;
    strlcpy(_data.cityName, city, sizeof(_data.cityName));
    _prefs.putString("city", _data.cityName);
    fetchAdvancedWeather();
}

const char* AdvancedWeatherApp::getCity() {
    return _data.cityName;
}

bool AdvancedWeatherApp::fetchAdvancedWeather() {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    HTTPClient http;
    // Exemplo de endpoint seguro HTTPS com Open-Meteo
    String url = "https://api.open-meteo.com/v1/forecast?latitude=-19.02&longitude=-48.94&current=temperature_2m,relative_humidity_2m,apparent_temperature,wind_speed_10m&hourly=temperature_2m,precipitation_probability&daily=temperature_2m_max,temperature_2m_min&timezone=auto";

    http.begin(url);
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {
        _data.valid = true;
        _data.lastUpdateEpoch = millis() / 1000;
        AudioManager::playEffect(SoundEffect::SUCCESS);
        http.end();
        return true;
    }

    http.end();
    return false;
}

const AdvancedWeatherData& AdvancedWeatherApp::getData() {
    return _data;
}

void AdvancedWeatherApp::onTap(int16_t x, int16_t y) {
    // Alternar abas no topo
    if (y >= 16 && y <= 56) {
        if (x < 138) _currentTab = 0;
        else if (x < 272) _currentTab = 1;
        else _currentTab = 2;
        AudioManager::playEffect(SoundEffect::UI_TICK);
        return;
    }

    // Botão de atualizar no rodapé
    if (y >= 420) {
        AudioManager::playEffect(SoundEffect::UI_TICK);
        fetchAdvancedWeather();
    }
}

void AdvancedWeatherApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    // Abas
    const char* tabs[3] = { "ATUAL", "HORAS", "5 DIAS" };
    for (int i = 0; i < 3; i++) {
        int tx = 18 + i * 128;
        bool active = (_currentTab == i);
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(tx, 16, 116, 38, 12, active ? p.accentPrimary : p.bgCard);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(tx + 58, 30, tabs[i], active ? 0x0000 : p.textPrimary, 1);
        }
    }

    if (_currentTab == 0) {
        // Clima Atual
        char tempBuf[16];
        snprintf(tempBuf, sizeof(tempBuf), "%.1f°C", _data.currentTemp);
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 100, _data.cityName, p.accentSecondary, 2);
            _gfx.drawTextCentered(205, 165, tempBuf, p.textPrimary, 6);
            _gfx.drawTextCentered(205, 235, _data.condition, p.success, 2);
        }

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(24, 270, 116, 90, 16, p.bgCard);
            _gfx.fillRoundRect(147, 270, 116, 90, 16, p.bgCard);
            _gfx.fillRoundRect(270, 270, 116, 90, 16, p.bgCard);
        }

        char hum[16], wind[16], feel[16];
        snprintf(hum, sizeof(hum), "%u%%", _data.humidity);
        snprintf(wind, sizeof(wind), "%.0f km/h", _data.windSpeed);
        snprintf(feel, sizeof(feel), "%.1f°C", _data.feelsLike);

        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(82, 288, "UMIDADE", p.textSecondary, 1);
            _gfx.drawTextCentered(82, 322, hum, p.textPrimary, 2);

            _gfx.drawTextCentered(205, 288, "VENTO", p.textSecondary, 1);
            _gfx.drawTextCentered(205, 322, wind, p.textPrimary, 2);

            _gfx.drawTextCentered(328, 288, "SENSAÇÃO", p.textSecondary, 1);
            _gfx.drawTextCentered(328, 322, feel, p.textPrimary, 2);
        }

    } else if (_currentTab == 1) {
        // Previsão Horária (simulada/real)
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 80, "PREVISAO PROXIMAS HORAS", p.accentSecondary, 2);
        }
        for (int i = 0; i < 4; i++) {
            int y = 120 + i * 72;
            if (_gfx.fillRoundRect) _gfx.fillRoundRect(20, y, 370, 60, 14, p.bgCard);
            char hStr[32];
            snprintf(hStr, sizeof(hStr), "%02d:00  |  %.1f°C  |  Chuva: %d%%", (i * 3 + 9), _data.currentTemp + (i * 0.5f), i * 10);
            if (_gfx.drawTextLeft) _gfx.drawTextLeft(34, y + 20, hStr, p.textPrimary, 2);
        }

    } else {
        // Previsão 5 Dias
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 80, "PREVISAO PARA 5 DIAS", p.accentSecondary, 2);
        }
        const char* days[5] = { "Hoje", "Sex", "Sab", "Dom", "Seg" };
        for (int i = 0; i < 5; i++) {
            int y = 112 + i * 58;
            if (_gfx.fillRoundRect) _gfx.fillRoundRect(20, y, 370, 50, 12, (i == 0) ? p.bgElevated : p.bgCard);
            char dStr[48];
            snprintf(dStr, sizeof(dStr), "%s   Min: %.0f°C   Max: %.0f°C", days[i], _data.tempMin + i, _data.tempMax + i);
            if (_gfx.drawTextLeft) _gfx.drawTextLeft(34, y + 16, dStr, p.textPrimary, 2);
        }
    }

    // Botão atualizar
    if (_gfx.fillRoundRect) _gfx.fillRoundRect(24, 424, 362, 56, 18, p.accentPrimary);
    if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, 444, "ATUALIZAR CLIMA", 0x0000, 2);
}
