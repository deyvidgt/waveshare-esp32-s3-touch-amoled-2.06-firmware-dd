#include "WiFiManager.h"
#include <WiFi.h>

WiFiManager::WiFiManager() : connected(false) {}

void WiFiManager::begin() {
    Serial.println("[WiFiManager] Inicializando subsistema Wi-Fi (Modo Station/Client desligado por padrão para economia)...");
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(true);
    connected = false;
}

void WiFiManager::connect(const char* ssid, const char* password) {
    if (!ssid) return;
    Serial.printf("[WiFiManager] Conectando a rede: %s...\n", ssid);
    WiFi.begin(ssid, password);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
        delay(500);
        Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
        connected = true;
        Serial.println("\n[WiFiManager] Conectado com sucesso!");
        Serial.print("[WiFiManager] IP: ");
        Serial.println(WiFi.localIP());
    } else {
        connected = false;
        Serial.println("\n[WiFiManager] Falha na conexao Wi-Fi.");
    }
}

void WiFiManager::disconnect() {
    WiFi.disconnect(true);
    connected = false;
    Serial.println("[WiFiManager] Desconectado.");
}

bool WiFiManager::isConnected() {
    if (WiFi.status() == WL_CONNECTED) {
        connected = true;
    } else {
        connected = false;
    }
    return connected;
}

String WiFiManager::getSSID() {
    if (isConnected()) {
        return WiFi.SSID();
    }
    return "Desconectado";
}
