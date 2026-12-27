#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

class WiFiManager {
public:
    WiFiManager();
    void begin();
    void connect(const char* ssid, const char* password);
    void disconnect();
    bool isConnected();
    String getSSID();

private:
    bool connected;
};

#endif // WIFI_MANAGER_H
