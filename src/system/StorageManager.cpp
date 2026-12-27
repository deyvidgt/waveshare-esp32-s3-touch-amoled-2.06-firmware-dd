// src/system/StorageManager.cpp
#include "StorageManager.h"
#include <LittleFS.h>
#include <SD.h>
#include <SPI.h>
#include "../config/PinConfig.h"

bool StorageManager::_littleFsMounted = false;
bool StorageManager::_sdMounted = false;

bool StorageManager::begin() {
    Serial.println("[StorageManager] Inicializando armazenamento (LittleFS e SD)...");

    // Correção de segurança: NUNCA usar LittleFS.begin(true) pois formata automaticamente
    // o sistema de arquivos em caso de falha de montagem, apagando dados do usuário.
    _littleFsMounted = LittleFS.begin(false);
    if (!_littleFsMounted) {
        Serial.println("[LittleFS] Aviso: Montagem normal falhou. Tentando montar sem formatar...");
        // Mantém desligado o formato automático para evitar perda de dados
    } else {
        Serial.println("[LittleFS] Montado com sucesso.");
    }

    // Inicialização segura do Cartão MicroSD (SPI)
    // Pinos padronizados: MOSI GPIO1, SCK GPIO2, MISO GPIO3, CS GPIO17
    SPI.begin(SD_SCK_PIN, SD_MISO_PIN, SD_MOSI_PIN, SD_CS_PIN);
    _sdMounted = SD.begin(SD_CS_PIN);
    if (_sdMounted) {
        Serial.println("[SD] Cartao MicroSD montado com sucesso.");
        if (!SD.exists("/watchfaces")) {
            SD.mkdir("/watchfaces");
        }
    } else {
        Serial.println("[SD] Aviso: Cartao MicroSD ausente ou nao inicializado.");
    }

    return _littleFsMounted || _sdMounted;
}

bool StorageManager::isLittleFsMounted() {
    return _littleFsMounted;
}

bool StorageManager::isSdMounted() {
    return _sdMounted;
}
