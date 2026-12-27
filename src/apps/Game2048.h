#ifndef GAME_2048_H
#define GAME_2048_H

#include <Arduino.h>

class Game2048 {
public:
    Game2048();
    void init();
    void move(uint8_t direction); // 0: Cima, 1: Baixo, 2: Esquerda, 3: Direita
    uint32_t getScore() const;
    bool isGameOver() const;
    uint16_t getBoardValue(int row, int col) const;

private:
    uint32_t score;
    bool gameOver;
    uint16_t board[4][4];
};

#endif // GAME_2048_H
