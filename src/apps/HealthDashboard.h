// src/apps/HealthDashboard.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

struct DailyStats {
    uint32_t steps = 6420;
    uint32_t stepGoal = 10000;
    float distanceKm = 4.8f;
    uint32_t caloriesKcal = 340;
    uint32_t activeMinutes = 45;
    uint32_t activeGoal = 60;
};

class HealthDashboard {
public:
    static void init(const CanvasGFX& gfx);
    static void setStepGoal(uint32_t goal);
    static uint32_t getStepGoal();
    static void addSteps(uint32_t count);
    static const DailyStats& getStats();
    static void onTap(int16_t x, int16_t y);
    static void draw();

private:
    static CanvasGFX _gfx;
    static DailyStats _stats;
    static Preferences _prefs;
    static int _currentTab; // 0: Resumo, 1: Metas, 2: Histórico 7D
};
