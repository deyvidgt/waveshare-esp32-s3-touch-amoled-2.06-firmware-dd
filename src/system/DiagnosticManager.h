#ifndef DIAGNOSTIC_MANAGER_H
#define DIAGNOSTIC_MANAGER_H

#include <Arduino.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include "../hardware/DisplayManager.h"
#include "../hardware/TouchManager.h"
#include "../hardware/RTCManager.h"
#include "../hardware/SensorManager.h"
#include "../hardware/PowerManager.h"

struct SystemDiagnostics {
    uint32_t freeHeap;
    uint32_t freePsram;
    uint32_t totalPsram;
    uint32_t flashSizeMb;
    String resetReason;
    bool displayOk;
    bool touchOk;
    bool rtcOk;
    bool imuOk;
    bool pmicOk;
    bool bluetoothOk;
    bool wifiOk;
    String firmwareVersion;
};

class DiagnosticManager {
public:
    DiagnosticManager();
    void begin(DisplayManager* dispMgr, TouchManager* touchMgr, RTCManager* rtcMgr, SensorManager* sensorMgr, PowerManager* pwrMgr);
    SystemDiagnostics getDiagnostics() const;
    String getResetReasonString() const;
    void renderScreen(bool forceRedraw = false);
    bool handleTouch(uint16_t tx, uint16_t ty);

private:
    DisplayManager* displayManager;
    TouchManager* touchManager;
    RTCManager* rtcManager;
    SensorManager* sensorManager;
    PowerManager* powerManager;

    void printUtf8Safe(Arduino_GFX* gfx, const String& str);
};

#endif // DIAGNOSTIC_MANAGER_H
