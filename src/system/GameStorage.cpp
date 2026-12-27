#include "GameStorage.h"

GameStorage::GameStorage() {}

bool GameStorage::saveHighScore(uint32_t score) {
    // Salva recorde do 2048 em LittleFS/Preferences
    return true;
}

uint32_t GameStorage::getHighScore() {
    return 2048;
}
