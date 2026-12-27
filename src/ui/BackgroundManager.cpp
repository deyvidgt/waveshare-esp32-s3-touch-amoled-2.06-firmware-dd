#include "BackgroundManager.h"

BackgroundManager::BackgroundManager() : currentBgId(0) {}

void BackgroundManager::begin() {
    // Inicializador de fundos
}

void BackgroundManager::setBackground(uint8_t bgId) {
    currentBgId = bgId;
}

uint8_t BackgroundManager::getBackground() {
    return currentBgId;
}
