#include "TiltMaze.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX TiltMaze::_gfx;
float TiltMaze::_ballX = 90.0f, TiltMaze::_ballY = 140.0f;
float TiltMaze::_vx = 0.0f, TiltMaze::_vy = 0.0f;
float TiltMaze::_ax = 0.0f, TiltMaze::_ay = 0.0f;
int TiltMaze::_goalX = 310, TiltMaze::_goalY = 410;
uint16_t TiltMaze::_score = 0;

void TiltMaze::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _score = 0;
    reset();
}

void TiltMaze::placeGoal() {
    _goalX = (int)random(65, _gfx.width - 65);
    _goalY = (int)random(110, _gfx.height - 75);
}

void TiltMaze::reset() {
    _ballX = 90.0f;
    _ballY = 140.0f;
    _vx = 0.0f;
    _vy = 0.0f;
    placeGoal();
}

void TiltMaze::setAccelG(float ax, float ay) {
    _ax = constrain(ax, -1.5f, 1.5f);
    _ay = constrain(ay, -1.5f, 1.5f);
}

void TiltMaze::update() {
    const float radius = 16.0f;
    const float accelGain = 0.65f;
    const float damping = 0.94f;

    _vx = (_vx + _ax * accelGain) * damping;
    _vy = (_vy + _ay * accelGain) * damping;

    _ballX += _vx;
    _ballY += _vy;

    const int minX = 24 + (int)radius, maxX = _gfx.width - 24 - (int)radius;
    const int minY = 66 + (int)radius, maxY = _gfx.height - 24 - (int)radius;

    if (_ballX < minX) { _ballX = minX; _vx = -_vx * 0.35f; }
    if (_ballX > maxX) { _ballX = maxX; _vx = -_vx * 0.35f; }
    if (_ballY < minY) { _ballY = minY; _vy = -_vy * 0.35f; }
    if (_ballY > maxY) { _ballY = maxY; _vy = -_vy * 0.35f; }

    const int bx = 135, by = 245, bw = 140, bh = 24;
    if (_ballX + radius > bx && _ballX - radius < bx + bw &&
        _ballY + radius > by && _ballY - radius < by + bh) {
        if (_ballY < by + bh * 0.5f) { _ballY = by - radius; _vy = -fabsf(_vy) * 0.35f; }
        else { _ballY = by + bh + radius; _vy = fabsf(_vy) * 0.35f; }
    }

    float dx = _ballX - _goalX;
    float dy = _ballY - _goalY;
    if (dx * dx + dy * dy < 34.0f * 34.0f) {
        _score++;
        AudioManager::playEffect(SoundEffect::SUCCESS);
        placeGoal();
    }
}

void TiltMaze::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    char hdr[32];
    snprintf(hdr, sizeof(hdr), "TILT MAZE  |  PTS: %u", _score);
    if (_gfx.drawTextCentered) _gfx.drawTextCentered(205, 24, hdr, p.accentSecondary, 2);

    if (_gfx.fillRoundRect) {
        _gfx.fillRoundRect(18, 60, _gfx.width - 36, _gfx.height - 78, 18, p.bgCard);
        _gfx.fillRoundRect(135, 245, 140, 24, 8, p.bgElevated);
    }
    if (_gfx.fillCircle) {
        _gfx.fillCircle(_goalX, _goalY, 20, p.success);
        _gfx.fillCircle((int)_ballX, (int)_ballY, 16, p.accentPrimary);
    }
}

uint16_t TiltMaze::score() { return _score; }
