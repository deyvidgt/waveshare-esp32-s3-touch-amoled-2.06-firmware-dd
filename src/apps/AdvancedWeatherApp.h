// src/apps/AdvancedWeatherApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

struct HourlyForecast {
    int hour;
    float temp;
    int pop; // Probability of precipitation %
    char condition[16];
};

struct DailyForecast {
    char dayName[8];
    float minTemp;
    float maxTemp;
    char condition[16];
};

struct AdvancedWeatherData {
    char cityName[32] = "Frutal";
    float currentTemp = 28.5f;
    float feelsLike = 30.0f;
    float tempMin = 22.0f;
    float tempMax = 33.0f;
    uint8_t humidity = 60;
    float windSpeed = 12.0f;
    char condition[24] = "Ensolarado";
    uint32_t lastUpdateEpoch = 0;
    bool valid = false;

    HourlyForecast hourly[6];
    DailyForecast daily[5];
};

class AdvancedWeatherApp {
public:
    static void init(const CanvasGFX& gfx);
    static void setCity(const char* city);
    static const char* getCity();
    static bool fetchAdvancedWeather();
    static const AdvancedWeatherData& getData();
    static void onTap(int16_t x, int16_t y);
    static void draw();

private:
    static CanvasGFX _gfx;
    static AdvancedWeatherData _data;
    static Preferences _prefs;
    static int _currentTab; // 0: Atual, 1: Horário, 2: 5 Dias
    static uint32_t _lastFetchMs;
};
