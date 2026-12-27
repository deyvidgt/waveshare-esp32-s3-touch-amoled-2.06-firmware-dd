// src/apps/UnitConverterApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class UnitConverterApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void draw();
private:
    static CanvasGFX _gfx;
    static int _category; // 0: Comprimento, 1: Velocidade, 2: Volume, 3: Área, 4: Moeda, 5: Temperatura
    static double _value;
};
