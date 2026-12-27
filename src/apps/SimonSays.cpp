#include "SimonSays.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX SimonSays::_gfx;
uint8_t SimonSays::_seq[SimonSays::MAX_SEQ] = {0};
int SimonSays::_length = 0;
int SimonSays::_showIndex = 0;
int SimonSays::_inputIndex = 0;
int SimonSays::_litPad = -1;
bool SimonSays::_showingSeq = false;
bool SimonSays::_gameOver = false;
uint32_t SimonSays::_stepMs = 0;

const uint16_t SimonSays::_padColors[4] = { 0x07E0, 0xF800, 0xFFE0, 0x05BF };
const uint16_t SimonSays::_padNotes[4]  = { 523, 659, 784, 1046 };

void SimonSays::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    startGame();
}

void SimonSays::startGame() {
    _length = 0;
    _gameOver = false;
    nextRound();
}

void SimonSays::nextRound() {
    if (_length < MAX_SEQ) {
        _seq[_length++] = (uint8_t)random(0, 4);
    }
    _showIndex = 0;
    _inputIndex = 0;
    _litPad = -1;
    _showingSeq = true;
    _stepMs = millis();
}

void SimonSays::onTap(int16_t x, int16_t y) {
    if (_gameOver) {
        startGame();
        return;
    }
    if (_showingSeq || y < 86 || y > 454) return;

    int col = (x < 205) ? 0 : 1;
    int row = (y < 270) ? 0 : 1;
    int pad = row * 2 + col;

    _litPad = pad;
    _stepMs = millis();
    AudioManager::playTone(_padNotes[pad], 140);

    if (pad == _seq[_inputIndex]) {
        _inputIndex++;
        if (_inputIndex >= _length) {
            AudioManager::playEffect(SoundEffect::SUCCESS);
            nextRound();
        }
    } else {
        _gameOver = true;
        AudioManager::playTone(180, 450);
    }
}

void SimonSays::update() {
    uint32_t now = millis();
    if (_showingSeq) {
        if (_litPad == -1 && now - _stepMs >= 260) {
            _litPad = _seq[_showIndex];
            _stepMs = now;
            AudioManager::playTone(_padNotes[_litPad], 220);
        } else if (_litPad != -1 && now - _stepMs >= 360) {
            _litPad = -1;
            _showIndex++;
            _stepMs = now;
            if (_showIndex >= _length) {
                _showingSeq = false;
            }
        }
    } else if (_litPad != -1 && now - _stepMs >= 220) {
        _litPad = -1;
    }
}

void SimonSays::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    char hdr[32];
    if (_gameOver) snprintf(hdr, sizeof(hdr), "GAME OVER  |  NV %d", _length);
    else snprintf(hdr, sizeof(hdr), "SIMON  |  NIVEL %d", _length);
    if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, 30, hdr, p.textPrimary, 2);

    const int coords[4][2] = { {22, 88}, {212, 88}, {22, 276}, {212, 276} };
    for (int i = 0; i < 4; i++) {
        uint16_t col = (_litPad == i) ? _padColors[i] : ThemeManager::blend565(_padColors[i], 0x0000, 185);
        if (_gfx.fillRoundRect) _gfx.fillRoundRect(coords[i][0], coords[i][1], 176, 176, 26, col);
    }

    if (_gfx.drawTextCentered) {
        const char* sub = _gameOver ? "Toque para recomecar" : (_showingSeq ? "Observa..." : "A tua vez");
        _gfx.drawTextCentered(205, 470, sub, p.textSecondary, 2);
    }
}
