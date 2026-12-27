// src/apps/WeatherApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Preferences.h>

struct WeatherData {
    char cityName[32] = "Frutal";
    float tempC = 28.5f;
    float feelsLike = 30.0f;
    float tempMin = 22.0f;
    float tempMax = 32.0f;
    uint8_t humidity = 65;
    float windKmh = 14.0f;
    char condition[24] = "Ensolarado";
    uint32_t lastUpdateEpoch = 0;
    bool valid = false;
};

class WeatherApp {
public:
    static void init(const CanvasGFX& gfx);
    static void setCity(const char* city);
    static const char* getCity();
    static bool fetchWeather();
    static const WeatherData& getData();
    static void onTap(int16_t x, int16_t y);
    static void draw();

private:
    static CanvasGFX _gfx;
    static WeatherData _data;
    static Preferences _prefs;
    static uint32_t _lastFetchMs;
};
