#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include <Arduino.h>

struct NotificationItem {
    char appName[24];
    char sender[24];
    char message[64];
    bool unread;
};

class BLEManager {
public:
    BLEManager();
    void begin();
    void update();
    bool isConnected() const;

    // Gerenciamento de Notificações
    static const int MAX_NOTIFICATIONS = 5;
    NotificationItem notifications[MAX_NOTIFICATIONS];
    int notificationCount;
    void addNotification(const char* app, const char* sender, const char* msg);
    void clearNotifications();

private:
    bool connected;
};

#endif // BLE_MANAGER_H
