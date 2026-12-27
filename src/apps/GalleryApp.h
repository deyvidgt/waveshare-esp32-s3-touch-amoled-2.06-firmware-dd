// src/apps/GalleryApp.h
#pragma once
#include <Arduino.h>
#include "../ui/MenuManager.h"

class GalleryApp {
public:
    static void init(const CanvasGFX& gfx);
    static void onTap(int16_t x, int16_t y);
    static void draw();
private:
    static CanvasGFX _gfx;
    static int _currentIndex;
    static int _totalImages;
};
