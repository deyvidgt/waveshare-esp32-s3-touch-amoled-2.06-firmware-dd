// src/system/LanguageManager.h
#pragma once
#include <Arduino.h>
#include <Preferences.h>

enum class LanguageID : uint8_t {
    PT_BR = 0,
    EN_US = 1,
    ES = 2,
    COUNT
};

enum class TranslationKey : uint16_t {
    SYS_TITLE = 0,
    BOOT_INIT,
    WELCOME_TITLE,
    WELCOME_PROMPT,
    BTN_CONTINUE,
    BTN_BACK,
    BTN_CANCEL,
    BTN_OK,
    BTN_DELETE,
    BTN_CLEAR,
    MENU_WATCHFACE,
    MENU_APPS,
    MENU_SETTINGS,
    MENU_NOTIF,
    MENU_CONTROL,
    MENU_WEATHER,
    MENU_HEALTH,
    MENU_MUSIC,
    MENU_VOICE,
    MENU_SOS,
    MENU_CALC,
    MENU_UNIT_CONV,
    MENU_FLASHLIGHT,
    MENU_GAMES,
    LABEL_BATTERY,
    LABEL_STEPS,
    LABEL_HEART_RATE,
    LABEL_CALORIES,
    LABEL_DISTANCE,
    LABEL_WEATHER,
    LABEL_TEMP,
    LABEL_HUMIDITY,
    LABEL_WIND,
    LABEL_SETTINGS,
    LABEL_ACCESSIBILITY,
    LABEL_LANGUAGE,
    LABEL_ABOUT,
    LABEL_SHUTDOWN,
    LABEL_RESTART,
    LABEL_LOCKED,
    LABEL_SWIPE_UNLOCK,
    LABEL_SOS_ACTIVE,
    LABEL_SOS_CANCEL,
    LABEL_SAVED,
    LABEL_ERROR,
    COUNT_KEYS
};

class LanguageManager {
public:
    static void init();
    static void setLanguage(LanguageID lang);
    static LanguageID getLanguage();
    static const char* get(TranslationKey key);
    static const char* getDayName(int dayOfWeek); // 0: Dom, 1: Seg...
    static const char* getMonthName(int month);   // 1: Jan, 2: Fev...

private:
    static LanguageID _currentLang;
    static Preferences _prefs;
};
