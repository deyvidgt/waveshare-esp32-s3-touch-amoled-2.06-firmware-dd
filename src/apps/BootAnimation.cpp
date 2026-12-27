// src/apps/BootAnimation.cpp
#include "BootAnimation.h"
#include <math.h>

CanvasGFX BootAnimation::_gfx;
uint32_t BootAnimation::_startTime = 0;
float BootAnimation::_angle = 0.0f;
bool BootAnimation::_finished = false;

void BootAnimation::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    reset();
}

void BootAnimation::reset() {
    _startTime = millis();
    _angle = 0.0f;
    _finished = false;
}

bool BootAnimation::isFinished() {
    return _finished;
}

void BootAnimation::update() {
    if (_finished) return;
    _angle += 0.08f;
    if (_angle > TWO_PI) _angle -= TWO_PI;

    // Animação de inicialização suavizada (ex: 2.5 segundos ou até periféricos estarem prontos)
    if (millis() - _startTime > 2500) {
        _finished = true;
    }
}

void BootAnimation::draw() {
    if (_gfx.fillRect) {
        _gfx.fillRect(0, 0, _gfx.width, _gfx.height, 0x0000); // Fundo AMOLED preto puro
    }

    if (_gfx.drawTextCentered) {
        _gfx.drawTextCentered(205, 190, "SMARTWATCH PRO", 0xFFFF, 3);
        _gfx.drawTextCentered(205, 235, "Inicializando sistema...", 0x8C71, 1);
    }

    // Desenho de bolinhas girando em círculo (estilo carregamento Windows)
    if (_gfx.fillCircle) {
        int cx = _gfx.width / 2;
        int cy = 320;
        int orbitRadius = 24;
        int dotRadius = 4;

        for (int i = 0; i < 5; i++) {
            float a = _angle + (i * (TWO_PI / 5.0f));
            int x = cx + (int)(cosf(a) * orbitRadius);
            int y = cy + (int)(sinf(a) * orbitRadius);
            uint16_t col = (i == 0) ? 0xFFFF : 0x7BEF; // Cabeça da órbita mais clara
            _gfx.fillCircle(x, y, dotRadius, col);
        }
    }
}
