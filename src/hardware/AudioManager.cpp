#include "AudioManager.h"
#include "../config/PinConfig.h"
#include <math.h>

uint8_t AudioManager::_volume = 75;
bool AudioManager::_muted = false;
bool AudioManager::_initialized = false;

void AudioManager::enableAmp(bool enable) {
    digitalWrite(PA_CTRL_PIN, enable ? HIGH : LOW);
}

bool AudioManager::init() {
    pinMode(PA_CTRL_PIN, OUTPUT);
    enableAmp(false);
    _initialized = true;
    return true;
}

void AudioManager::setVolume(uint8_t vol) {
    _volume = constrain(vol, 0, 100);
}

uint8_t AudioManager::getVolume() { return _volume; }
void AudioManager::setMuted(bool mute) { _muted = mute; }
bool AudioManager::isMuted() { return _muted; }

void AudioManager::playTone(uint16_t freqHz, uint16_t durationMs) {
    if (!_initialized || _muted || _volume == 0 || freqHz == 0) return;
    enableAmp(true);
    delay(durationMs);
    enableAmp(false);
}

void AudioManager::playEffect(SoundEffect fx) {
    switch (fx) {
        case SoundEffect::UI_TICK:
            playTone(1800, 12);
            break;
        case SoundEffect::NOTIFICATION:
            playTone(880, 90);
            delay(30);
            playTone(1318, 140);
            break;
        case SoundEffect::ALARM_CHIME:
            for (int i = 0; i < 3; i++) {
                playTone(1046, 100);
                delay(60);
            }
            break;
        case SoundEffect::SUCCESS:
            playTone(587, 80);
            playTone(880, 150);
            break;
        case SoundEffect::WATER_EJECT:
            playTone(165, 1800);
            break;
    }
}
