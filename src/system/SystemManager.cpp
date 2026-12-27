#include "SystemManager.h"
#include "StorageManager.h"
#include "LanguageManager.h"
#include "UserSettings.h"
#include "AccessibilitySettings.h"
#include "AnimationSettings.h"
#include "../hardware/ButtonManager.h"
#include "../system/GlobalInputManager.h"
#include <Arduino.h>

SystemManager::SystemManager() {}

void SystemManager::begin() {
    Serial.println("[SystemManager] Inicializando subsistemas centrais...");

    // 1. Inicializa o LanguageManager (i18n)
    LanguageManager::init();

    // 2. Inicializa Preferências de Usuário, Acessibilidade e Animações
    UserSettings::init();
    AccessibilitySettings::init();
    AnimationSettings::init();

    // 3. Inicializa o StorageManager de forma segura (sem formatar LittleFS)
    StorageManager::begin();

    // 4. Inicializa o gerenciador de botões físicos e entrada global
    GlobalInputManager::init();

    Serial.println("[SystemManager] Todos os subsistemas centrais inicializados.");
}

void SystemManager::update() {
    GlobalInputManager::update();
}
