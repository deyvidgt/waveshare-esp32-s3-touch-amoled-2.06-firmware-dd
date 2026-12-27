// src/connectivity/NotificationCenter.cpp
#include "NotificationCenter.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"
#include <string.h>

WatchNotification NotificationCenter::_items[NotificationCenter::MAX_ITEMS];
int NotificationCenter::_count = 0;

void NotificationCenter::init() {
    _count = 0;
}

void NotificationCenter::push(const char* app, const char* title, const char* body, uint32_t timestampSec) {
    if (_count > 0) {
        const WatchNotification& last = _items[_count - 1];
        if (strcmp(last.app, app) == 0 && strcmp(last.title, title) == 0 && strcmp(last.body, body) == 0) {
            return;
        }
    }

    if (_count >= MAX_ITEMS) {
        for (int i = 0; i < MAX_ITEMS - 1; i++) {
            _items[i] = _items[i + 1];
        }
        _count = MAX_ITEMS - 1;
    }

    WatchNotification& n = _items[_count++];
    n.id = millis();

    // Normalização inteligente de ícone/app para notificações conhecidas
    if (app && (strcasestr(app, "whats") || strcasestr(app, "wapp"))) {
        strlcpy(n.app, "[WhatsApp]", sizeof(n.app));
    } else if (app && strcasestr(app, "telegram")) {
        strlcpy(n.app, "[Telegram]", sizeof(n.app));
    } else if (app && strcasestr(app, "gmail")) {
        strlcpy(n.app, "[E-mail]", sizeof(n.app));
    } else if (app && strcasestr(app, "call")) {
        strlcpy(n.app, "[Chamada]", sizeof(n.app));
    } else {
        strlcpy(n.app, app ? app : "BLE", sizeof(n.app));
    }

    strlcpy(n.title, title ? title : "", sizeof(n.title));
    strlcpy(n.body, body ? body : "", sizeof(n.body));
    n.timestampSec = timestampSec > 0 ? timestampSec : (millis() / 1000);
    n.unread = true;

    AudioManager::playEffect(SoundEffect::NOTIFICATION);
    VibrationManager::pulse(250);
}

int NotificationCenter::count() { return _count; }

int NotificationCenter::unreadCount() {
    int c = 0;
    for (int i = 0; i < _count; i++) {
        if (_items[i].unread) c++;
    }
    return c;
}

const WatchNotification* NotificationCenter::get(int index) {
    if (index < 0 || index >= _count) return nullptr;
    return &_items[_count - 1 - index];
}

void NotificationCenter::markRead(int index) {
    if (index < 0 || index >= _count) return;
    _items[_count - 1 - index].unread = false;
}

void NotificationCenter::remove(int index) {
    if (index < 0 || index >= _count) return;
    int realIdx = _count - 1 - index;
    for (int i = realIdx; i < _count - 1; i++) {
        _items[i] = _items[i + 1];
    }
    _count--;
}

void NotificationCenter::clearAll() {
    _count = 0;
}
