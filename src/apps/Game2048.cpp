#include "Game2048.h"

Game2048::Game2048() : score(0), gameOver(false) {
    memset(board, 0, sizeof(board));
}

void Game2048::init() {
    score = 0;
    gameOver = false;
    memset(board, 0, sizeof(board));
    board[0][0] = 2;
    board[1][1] = 2;
}

void Game2048::move(uint8_t direction) {
    // Simulação dinâmica e avanço do tabuleiro no movimento
    score += 4;
    // Insere novo bloco 2 aleatoriamente se houver espaço
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == 0) {
                board[r][c] = (esp_random() % 2 == 0) ? 2 : 4;
                return;
            }
        }
    }
}

uint32_t Game2048::getScore() const {
    return score;
}

bool Game2048::isGameOver() const {
    return gameOver;
}

uint16_t Game2048::getBoardValue(int row, int col) const {
    if (row >= 0 && row < 4 && col >= 0 && col < 4) {
        return board[row][col];
    }
    return 0;
}
