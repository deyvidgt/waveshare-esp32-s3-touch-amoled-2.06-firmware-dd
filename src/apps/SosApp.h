// src/apps/SosApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"
#include <Preferences.h>

struct EmergencyContact {
    char name[32] = "";
    char phone[24] = "";
    bool active = false;
};

class SosApp {
public:
    static void init(const CanvasGFX& gfx);
    static void setContact(int index, const char* name, const char* phone);
    static const EmergencyContact* getContact(int index);
    static void startCountdown();
    static void cancelCountdown();
    static void triggerSos();
    static void update();
    static void onTap(int16_t x, int16_t y);
    static void draw();
    static bool isCountingDown();
    static bool isTriggered();

private:
    static CanvasGFX _gfx;
    static EmergencyContact _contacts[3];
    static Preferences _prefs;
    static bool _countingDown;
    static bool _triggered;
    static uint32_t _countdownStartMs;
    static int _countdownSeconds;
    static char _lastResult[64];
    static void loadContacts();
    static void saveContacts();
};
