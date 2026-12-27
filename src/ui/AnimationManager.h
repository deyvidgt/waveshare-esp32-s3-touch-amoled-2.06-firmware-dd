#pragma once
#include <Arduino.h>

enum class EaseType {
    LINEAR,
    EASE_OUT_CUBIC,
    EASE_IN_OUT_QUAD,
    EASE_OUT_BACK
};

struct Tween {
    bool active = false;
    float startVal = 0.0f;
    float endVal = 0.0f;
    float* target = nullptr;
    uint32_t startTime = 0;
    uint32_t duration = 0;
    EaseType ease = EaseType::EASE_OUT_CUBIC;
};

class AnimationManager {
public:
    static constexpr int MAX_TWEENS = 16;
    static void init();
    static void update();
    static int startTween(float* target, float from, float to, uint32_t durationMs, EaseType ease = EaseType::EASE_OUT_CUBIC);
    static void stopAll();
    static bool hasActiveAnimations();

private:
    static Tween _tweens[MAX_TWEENS];
    static float applyEase(float t, EaseType ease);
};
