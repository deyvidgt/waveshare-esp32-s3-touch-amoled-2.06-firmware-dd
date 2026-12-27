#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class SimonSays {
public:
    static constexpr int MAX_SEQ = 24;
    static void init(const CanvasGFX& gfx);
    static void startGame();
    static void onTap(int16_t x, int16_t y);
    static void update();
    static void draw();

private:
    static CanvasGFX _gfx;
    static uint8_t _seq[MAX_SEQ];
    static int _length;
    static int _showIndex;
    static int _inputIndex;
    static int _litPad;
    static bool _showingSeq;
    static bool _gameOver;
    static uint32_t _stepMs;
    static const uint16_t _padColors[4];
    static const uint16_t _padNotes[4];
    static void nextRound();
};
