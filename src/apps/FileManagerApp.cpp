#include "FileManagerApp.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"
#include "../hardware/VibrationManager.h"

CanvasGFX FileManagerApp::_gfx;
char FileManagerApp::currentPath[64] = "/";
File FileManagerApp::rootDir;
int FileManagerApp::fileCount = 0;
char FileManagerApp::fileNames[16][32];
bool FileManagerApp::isDir[16];
size_t FileManagerApp::fileSizes[16];
int FileManagerApp::scrollOffset = 0;

void FileManagerApp::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    strcpy(currentPath, "/");
    refreshList();
}

void FileManagerApp::refreshList() {
    fileCount = 0;
    if (!SD.begin(SD_CS_PIN)) {
        Serial.println("[FileManager] Erro ao montar cartao MicroSD");
        return;
    }

    File dir = SD.open(currentPath);
    if (!dir || !dir.isDirectory()) {
        Serial.println("[FileManager] Caminho invalido ou nao e diretorio");
        return;
    }

    File file = dir.openNextFile();
    while (file && fileCount < 16) {
        strncpy(fileNames[fileCount], file.name(), sizeof(fileNames[0]) - 1);
        fileNames[fileCount][sizeof(fileNames[0]) - 1] = '\0';
        isDir[fileCount] = file.isDirectory();
        fileSizes[fileCount] = file.size();
        fileCount++;
        file = dir.openNextFile();
    }
    dir.close();
}

void FileManagerApp::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    // Header
    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 24, "GERENCIADOR SD", p.accentPrimary, 2);
        char pathInfo[64];
        snprintf(pathInfo, sizeof(pathInfo), "Dir: %s (%d itens)", currentPath, fileCount);
        _gfx.drawTextCentered(205, 54, pathInfo, p.textSecondary, 1);
    }

    // Lista de arquivos
    int yStart = 85;
    for (int i = 0; i < fileCount && i < 6; i++) {
        int y = yStart + i * 58;
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(16, y, 378, 52, 12, p.bgCard);
        }
        if (_gfx.drawTextLeft) {
            char label[64];
            if (isDir[i]) {
                snprintf(label, sizeof(label), "[DIR] %s", fileNames[i]);
            } else {
                snprintf(label, sizeof(label), "%s (%u B)", fileNames[i], (unsigned)fileSizes[i]);
            }
            _gfx.drawTextLeft(30, y + 16, label, p.textPrimary, 1);
        }
    }

    if (fileCount == 0) {
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 250, "Nenhum arquivo ou SD nao inserido", p.textSecondary, 1);
        }
    }
}

void FileManagerApp::onTap(int16_t x, int16_t y) {
    if (y < 85) return;
    int index = (y - 85) / 58 + scrollOffset;
    if (index >= 0 && index < fileCount) {
        AudioManager::playEffect(SoundEffect::UI_TICK);
        VibrationManager::pulse(50);
        if (isDir[index]) {
            if (strcmp(fileNames[index], "..") == 0) {
                char* lastSlash = strrchr(currentPath, '/');
                if (lastSlash && lastSlash != currentPath) {
                    *lastSlash = '\0';
                } else {
                    strcpy(currentPath, "/");
                }
            } else {
                if (strcmp(currentPath, "/") != 0) {
                    strcat(currentPath, "/");
                }
                strcat(currentPath, fileNames[index]);
            }
            refreshList();
        } else {
            Serial.printf("[FileManager] Arquivo selecionado: %s/%s\n", currentPath, fileNames[index]);
        }
    }
}
