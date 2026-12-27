#ifndef GAME_STORAGE_H
#define GAME_STORAGE_H

#include <Arduino.h>

class GameStorage {
public:
    GameStorage();
    bool saveHighScore(uint32_t score);
    uint32_t getHighScore();
};

#endif // GAME_STORAGE_H
