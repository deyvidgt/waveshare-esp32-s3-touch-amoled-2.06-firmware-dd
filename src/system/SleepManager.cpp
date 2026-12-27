#include "SleepManager.h"

SleepManager::SleepManager() : screenOff(false) {}

void SleepManager::begin() {
    // Configuração inicial de suspensão
}

void SleepManager::goToSleep() {
    screenOff = true;
    // Desligar backlight / entrar em modo baixo consumo
}

void SleepManager::wakeUp() {
    screenOff = false;
    // Restaurar backlight / display
}

bool SleepManager::isScreenOff() {
    return screenOff;
}
