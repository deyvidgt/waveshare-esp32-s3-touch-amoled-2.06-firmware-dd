#include "BLEManager.h"
#include <NimBLEDevice.h>

class ServerCallbacks : public NimBLEServerCallbacks {
    BLEManager* manager;
public:
    ServerCallbacks(BLEManager* m) : manager(m) {}
    void onConnect(NimBLEServer* pServer) {
        Serial.println("[BLEManager] Dispositivo conectado!");
    }
    void onDisconnect(NimBLEServer* pServer) {
        Serial.println("[BLEManager] Dispositivo desconectado. Reiniciando advertising...");
        NimBLEDevice::getAdvertising()->start();
    }
};

BLEManager::BLEManager() : connected(false), notificationCount(0) {
    memset(notifications, 0, sizeof(notifications));
}

void BLEManager::begin() {
    Serial.println("[BLEManager] Inicializando Servidor BLE (Smartwatch Pro)...");

    NimBLEDevice::init("SmartwatchPro_BLE");
    NimBLEDevice::setPower(ESP_PWR_LVL_P9);

    NimBLEServer *pServer = NimBLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks(this));

    NimBLEService *pService = pServer->createService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");

    NimBLECharacteristic *pCharacteristic = pService->createCharacteristic(
        "6E400002-B5A3-F393-E0A9-E50E24DCCA9E",
        NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::NOTIFY
    );

    pService->start();

    NimBLEAdvertising *pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->addServiceUUID("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
    pAdvertising->start();

    connected = false;
    Serial.println("[BLEManager] Servidor BLE iniciado e anunciado com sucesso.");
}

void BLEManager::update() {
    NimBLEServer* pServer = NimBLEDevice::getServer();
    if (pServer) {
        connected = (pServer->getConnectedCount() > 0);
    }
}

bool BLEManager::isConnected() const {
    return connected;
}

void BLEManager::addNotification(const char* app, const char* sender, const char* msg) {
    for (int i = MAX_NOTIFICATIONS - 1; i > 0; i--) {
        notifications[i] = notifications[i - 1];
    }

    strncpy(notifications[0].appName, app, sizeof(notifications[0].appName) - 1);
    strncpy(notifications[0].sender, sender, sizeof(notifications[0].sender) - 1);
    strncpy(notifications[0].message, msg, sizeof(notifications[0].message) - 1);
    notifications[0].unread = true;

    if (notificationCount < MAX_NOTIFICATIONS) {
        notificationCount++;
    }

    Serial.printf("[Notificação BLE] [%s] %s: %s\n", app, sender, msg);
}

void BLEManager::clearNotifications() {
    notificationCount = 0;
    memset(notifications, 0, sizeof(notifications));
}
