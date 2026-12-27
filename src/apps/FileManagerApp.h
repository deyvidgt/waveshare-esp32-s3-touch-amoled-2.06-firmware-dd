#ifndef FILE_MANAGER_APP_H
#define FILE_MANAGER_APP_H

#include <Arduino.h>
#include <SD.h>
#include "../ui/MenuManager.h"

class FileManagerApp {
public:
    static void init(const CanvasGFX& gfx);
    static void draw();
    static void onTap(int16_t x, int16_t y);
    static void refreshList();

private:
    static CanvasGFX _gfx;
    static char currentPath[64];
    static File rootDir;
    static int fileCount;
    static char fileNames[16][32];
    static bool isDir[16];
    static size_t fileSizes[16];
    static int scrollOffset;
};

#endif // FILE_MANAGER_APP_H
