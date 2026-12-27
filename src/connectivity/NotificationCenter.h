// src/connectivity/NotificationCenter.h
#pragma once
#include <Arduino.h>

struct WatchNotification {
    uint32_t id = 0;
    char app[24] = "";
    char title[40] = "";
    char body[128] = "";
    uint32_t timestampSec = 0;
    bool unread = true;
};

class NotificationCenter {
public:
    static constexpr int MAX_ITEMS = 30;
    static void init();
    static void push(const char* app, const char* title, const char* body, uint32_t timestampSec = 0);
    static int count();
    static int unreadCount();
    static const WatchNotification* get(int index);
    static void markRead(int index);
    static void remove(int index);
    static void clearAll();

private:
    static WatchNotification _items[MAX_ITEMS];
    static int _count;
};
