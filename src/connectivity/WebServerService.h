#ifndef WEB_SERVER_SERVICE_H
#define WEB_SERVER_SERVICE_H

#include <Arduino.h>

class WebServerService {
public:
    static void init();
    static void handleClient();
    static bool isRunning();
    static void stop();
};

#endif // WEB_SERVER_SERVICE_H
