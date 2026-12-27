#include "AnimationManager.h"
#include <cmath>

Tween AnimationManager::_tweens[AnimationManager::MAX_TWEENS];

void AnimationManager::init() {
    stopAll();
}

void AnimationManager::update() {
    uint32_t now = millis();
    for (int i = 0; i < MAX_TWEENS; i++) {
        if (!_tweens[i].active) continue;

        uint32_t elapsed = now - _tweens[i].startTime;
        float t = (_tweens[i].duration > 0) ? ((float)elapsed / (float)_tweens[i].duration) : 1.0f;

        if (t >= 1.0f) {
            t = 1.0f;
            if (_tweens[i].target) {
                *_tweens[i].target = _tweens[i].endVal;
            }
            _tweens[i].active = false;
        } else {
            float eased = applyEase(t, _tweens[i].ease);
            float val = _tweens[i].startVal + (_tweens[i].endVal - _tweens[i].startVal) * eased;
            if (_tweens[i].target) {
                *_tweens[i].target = val;
            }
        }
    }
}

int AnimationManager::startTween(float* target, float from, float to, uint32_t durationMs, EaseType ease) {
    for (int i = 0; i < MAX_TWEENS; i++) {
        if (!_tweens[i].active) {
            _tweens[i].active = true;
            _tweens[i].target = target;
            _tweens[i].startVal = from;
            _tweens[i].endVal = to;
            _tweens[i].startTime = millis();
            _tweens[i].duration = durationMs;
            _tweens[i].ease = ease;
            if (target) *target = from;
            return i;
        }
    }
    return -1; // Sem slots livres
}

void AnimationManager::stopAll() {
    for (int i = 0; i < MAX_TWEENS; i++) {
        _tweens[i].active = false;
    }
}

bool AnimationManager::hasActiveAnimations() {
    for (int i = 0; i < MAX_TWEENS; i++) {
        if (_tweens[i].active) return true;
    }
    return false;
}

float AnimationManager::applyEase(float t, EaseType ease) {
    switch (ease) {
        case EaseType::LINEAR:
            return t;
        case EaseType::EASE_OUT_CUBIC: {
            float f = t - 1.0f;
            return f * f * f + 1.0f;
        }
        case EaseType::EASE_IN_OUT_QUAD:
            return t < 0.5f ? 2.0f * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 2.0f) / 2.0f;
        case EaseType::EASE_OUT_BACK: {
            float c1 = 1.70158f;
            float c3 = c1 + 1.0f;
            return 1.0f + c3 * std::pow(t - 1.0f, 3.0f) + c1 * std::pow(t - 1.0f, 2.0f);
        }
        default:
            return t;
    }
}
