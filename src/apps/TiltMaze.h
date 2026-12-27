#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class TiltMaze {
public:
    static void init(const CanvasGFX& gfx);
    static void reset();
    static void setAccelG(float ax, float ay); // Alimentar com QMI8658
    static void update();
    static void draw();
    static uint16_t score();

private:
    static CanvasGFX _gfx;
    static float _ballX, _ballY;
    static float _vx, _vy;
    static float _ax, _ay;
    static int _goalX, _goalY;
    static uint16_t _score;
    static void placeGoal();
};
