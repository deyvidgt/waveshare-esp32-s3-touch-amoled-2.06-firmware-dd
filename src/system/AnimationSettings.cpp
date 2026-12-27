// src/system/AnimationSettings.cpp
#include "AnimationSettings.h"

Preferences AnimationSettings::_prefs;
bool AnimationSettings::_enabled = true;
bool AnimationSettings::_fast = false;

void AnimationSettings::init() {
    _prefs.begin("anim_settings", false);
    _enabled = _prefs.getBool("enabled", true);
    _fast = _prefs.getBool("fast", false);
}

bool AnimationSettings::areAnimationsEnabled() {
    return _enabled;
}

void AnimationSettings::setAnimationsEnabled(bool enabled) {
    _enabled = enabled;
    _prefs.putBool("enabled", _enabled);
}

bool AnimationSettings::isFastSpeed() {
    return _fast;
}

void AnimationSettings::setFastSpeed(bool fast) {
    _fast = fast;
    _prefs.putBool("fast", _fast);
}
