#include "ScreenManager.h"

ScreenManager::ScreenManager() : currentScreen(0) {}

void ScreenManager::begin() {
    // Inicializador do gerenciador de telas
}

void ScreenManager::setScreen(uint8_t screenId) {
    currentScreen = screenId;
}
