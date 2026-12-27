#ifndef WATCH_FACE_MANAGER_H
#define WATCH_FACE_MANAGER_H

#include <Arduino.h>
#include <Preferences.h>
#include "../hardware/DisplayManager.h"
#include "../hardware/RTCManager.h"
#include "../hardware/SensorManager.h"
#include "../hardware/PowerManager.h"
#include "../connectivity/BLEManager.h"

enum WatchFaceStyle {
    FACE_DIGITAL = 0,
    FACE_ANALOG = 1,
    FACE_SPORT = 2,
    FACE_FUTURISTIC = 3,
    FACE_COUNT = 4
};

class WatchFaceManager {
public:
    WatchFaceManager();
    void begin(DisplayManager* dispMgr, RTCManager* rtcMgr, SensorManager* sensorMgr, PowerManager* pwrMgr);
    void renderActiveFace(bool forceRedraw = false);

    WatchFaceStyle getActiveStyle() const { return activeStyle; }
    void setActiveStyle(WatchFaceStyle style);
    void cycleStyle();

    // Preferências de customização
    uint16_t getAccentColor() const { return accentColor; }
    void setAccentColor(uint16_t color) { accentColor = color; savePreferences(); }
    bool isShowDate() const { return showDate; }
    void setShowDate(bool show) { showDate = show; savePreferences(); }
    bool isShowSeconds() const { return showSeconds; }
    void setShowSeconds(bool show) { showSeconds = show; savePreferences(); }

    void savePreferences();
    void loadPreferences();

private:
    DisplayManager* displayManager;
    RTCManager* rtcManager;
    SensorManager* sensorManager;
    PowerManager* powerManager;
    Preferences prefs;

    WatchFaceStyle activeStyle;
    uint16_t accentColor;
    bool showDate;
    bool showSeconds;

    void renderDigital(bool forceRedraw);
    void renderAnalog(bool forceRedraw);
    void renderSport(bool forceRedraw);
    void renderFuturistic(bool forceRedraw);
    void printUtf8Safe(Arduino_GFX* gfx, const String& str);
};

#endif // WATCH_FACE_MANAGER_H
