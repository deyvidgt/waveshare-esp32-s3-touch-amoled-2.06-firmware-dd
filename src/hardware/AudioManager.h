#pragma once
#include <Arduino.h>

enum class SoundEffect {
    UI_TICK,
    NOTIFICATION,
    ALARM_CHIME,
    SUCCESS,
    WATER_EJECT
};

class AudioManager {
public:
    static bool init();
    static void setVolume(uint8_t vol); // 0 - 100
    static uint8_t getVolume();
    static void setMuted(bool mute);
    static bool isMuted();
    static void playTone(uint16_t freqHz, uint16_t durationMs);
    static void playEffect(SoundEffect fx);

private:
    static uint8_t _volume;
    static bool _muted;
    static bool _initialized;
    static void enableAmp(bool enable);
};
