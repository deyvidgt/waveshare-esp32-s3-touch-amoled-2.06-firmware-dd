#include "ActivityManager.h"

ActivityManager::ActivityManager()
    : sensorManager(nullptr), rtcManager(nullptr),
      currentSteps(0), distanceMeters(0), calories(0), activeMinutes(0), strideLengthCm(70),
      dailyGoal(8000), goalReachedNotified(false),
      sedentaryEnabled(true), sedentaryIntervalMin(60), lastMovementMillis(0),
      lastActiveMinuteCheck(0), lastRecordedDay(-1) {}

void ActivityManager::begin(SensorManager* sensorMgr, RTCManager* rtcMgr) {
    sensorManager = sensorMgr;
    rtcManager = rtcMgr;
    loadPreferences();
    lastMovementMillis = millis();
    lastActiveMinuteCheck = millis();

    if (rtcManager && rtcManager->isInitialized()) {
        DateTime dt = rtcManager->getDateTime();
        lastRecordedDay = dt.day;
    }
}

void ActivityManager::loadPreferences() {
    prefs.begin("activity", true);
    dailyGoal = prefs.getUInt("dailyGoal", 8000);
    sedentaryEnabled = prefs.getBool("sedEnabled", true);
    sedentaryIntervalMin = prefs.getUInt("sedInterval", 60);
    currentSteps = prefs.getUInt("todaySteps", 0);
    prefs.end();

    distanceMeters = (currentSteps * strideLengthCm) / 100;
    calories = currentSteps * 0.04f; // Estimativa aproximada (não médica)
}

void ActivityManager::savePreferences() {
    prefs.begin("activity", false);
    prefs.putUInt("dailyGoal", dailyGoal);
    prefs.putBool("sedEnabled", sedentaryEnabled);
    prefs.putUInt("sedInterval", sedentaryIntervalMin);
    prefs.putUInt("todaySteps", currentSteps);
    prefs.end();
}

void ActivityManager::setDailyGoal(uint32_t goal) {
    dailyGoal = goal;
    savePreferences();
}

void ActivityManager::setSedentaryAlertEnabled(bool enabled) {
    sedentaryEnabled = enabled;
    savePreferences();
}

void ActivityManager::setSedentaryIntervalMinutes(uint32_t minutes) {
    sedentaryIntervalMin = minutes;
    savePreferences();
}

void ActivityManager::update() {
    if (!sensorManager) return;

    // Leitura real dos dados da IMU QMI8658
    float ax = sensorManager->getAccX();
    float ay = sensorManager->getAccY();
    float az = sensorManager->getAccZ();

    // Magnitude do vetor de aceleração (gravidade ~ 1.0g)
    float accelMag = sqrt(ax * ax + ay * ay + az * az);

    // Algoritmo de detecção de passo real por limiar dinâmico e filtro anti-duplicação
    static float lastMag = 1.0f;
    static unsigned long lastStepTime = 0;
    unsigned long now = millis();

    // Detecta pico de aceleração típico de passo (excedendo 1.15g com intervalo mínimo de 300ms entre passos)
    if (accelMag > 1.15f && lastMag <= 1.15f && (now - lastStepTime > 300)) {
        lastStepTime = now;
        currentSteps++;
        distanceMeters = (currentSteps * strideLengthCm) / 100;
        calories = (uint32_t)(currentSteps * 0.04f);
        lastMovementMillis = now; // Reseta timer de sedentarismo

        // Salva periodicamente a cada 50 passos para preservar flash/preferences
        if (currentSteps % 50 == 0) {
            savePreferences();
        }
    }
    lastMag = accelMag;

    // Atualização de minutos ativos (se houve movimento recente nos últimos 60 segundos)
    if (now - lastActiveMinuteCheck >= 60000) {
        lastActiveMinuteCheck = now;
        if (now - lastMovementMillis < 120000) {
            activeMinutes++;
        }
    }

    // Virada de dia automática
    if (rtcManager && rtcManager->isInitialized()) {
        DateTime dt = rtcManager->getDateTime();
        if (lastRecordedDay != -1 && lastRecordedDay != dt.day) {
            saveToday(); // Salva histórico do dia anterior
            currentSteps = 0;
            distanceMeters = 0;
            calories = 0;
            activeMinutes = 0;
            goalReachedNotified = false;
            lastRecordedDay = dt.day;
            savePreferences();
        }
    }
}

bool ActivityManager::checkSedentaryAlert() {
    if (!sedentaryEnabled) return false;
    unsigned long inactiveDurationMin = (millis() - lastMovementMillis) / 60000UL;
    return (inactiveDurationMin >= sedentaryIntervalMin);
}

ActivityDayRecord ActivityManager::getHistory(int daysAgo) const {
    ActivityDayRecord rec = {0, 0, 0, 0};
    char key[16];
    snprintf(key, sizeof(key), "hist_%d", daysAgo);

    Preferences p;
    p.begin("activity", true);
    rec.steps = p.getUInt(key, daysAgo == 0 ? currentSteps : 0);
    p.end();

    rec.distanceMeters = (rec.steps * strideLengthCm) / 100;
    rec.calories = (uint32_t)(rec.steps * 0.04f);
    rec.activeMinutes = rec.steps / 100; // Estimativa proporcional
    return rec;
}

void ActivityManager::saveToday() {
    Preferences p;
    p.begin("activity", false);
    // Desloca histórico anterior (hist_4 = hist_3, etc.)
    for (int i = 4; i > 0; i--) {
        char oldKey[16], newKey[16];
        snprintf(oldKey, sizeof(oldKey), "hist_%d", i - 1);
        snprintf(newKey, sizeof(newKey), "hist_%d", i);
        uint32_t val = p.getUInt(oldKey, 0);
        p.putUInt(newKey, val);
    }
    p.putUInt("hist_0", currentSteps);
    p.end();
}
