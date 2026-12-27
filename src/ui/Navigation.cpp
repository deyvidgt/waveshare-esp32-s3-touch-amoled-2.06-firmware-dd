#include "Navigation.h"

ScreenID Navigation::_stack[Navigation::MAX_STACK];
int Navigation::_top = 0;

void Navigation::init() {
    _top = 0;
    _stack[0] = ScreenID::WATCHFACE;
}

void Navigation::push(ScreenID screen) {
    if (_stack[_top] == screen) return;
    if (_top < MAX_STACK - 1) {
        _stack[++_top] = screen;
    }
}

void Navigation::pop() {
    if (_top > 0) {
        _top--;
    }
}

void Navigation::goHome() {
    _top = 0;
    _stack[0] = ScreenID::WATCHFACE;
}

ScreenID Navigation::current() {
    return _stack[_top];
}

SwipeDir Navigation::detectSwipe(int16_t startX, int16_t startY, int16_t endX, int16_t endY, uint32_t durationMs) {
    if (durationMs > 600) return SwipeDir::NONE;
    int16_t dx = endX - startX;
    int16_t dy = endY - startY;
    const int16_t threshold = 55; // Calibrado para tela 410x502

    if (abs(dx) > abs(dy) && abs(dx) > threshold) {
        return (dx > 0) ? SwipeDir::RIGHT : SwipeDir::LEFT;
    }
    if (abs(dy) > abs(dx) && abs(dy) > threshold) {
        return (dy > 0) ? SwipeDir::DOWN : SwipeDir::UP;
    }
    return SwipeDir::NONE;
}

void Navigation::handleGesture(SwipeDir dir, int16_t startX, int16_t startY) {
    if (dir == SwipeDir::NONE) return;
    ScreenID cur = current();

    // Gesto universal de voltar pela borda esquerda (estilo iOS/WearOS)
    if (dir == SwipeDir::RIGHT && startX < 45 && cur != ScreenID::WATCHFACE) {
        pop();
        return;
    }

    if (cur == ScreenID::WATCHFACE) {
        if (dir == SwipeDir::DOWN) push(ScreenID::CONTROL_CENTER);
        else if (dir == SwipeDir::UP) push(ScreenID::NOTIFICATIONS);
        else if (dir == SwipeDir::LEFT) push(ScreenID::WIDGET_CARDS);
        else if (dir == SwipeDir::RIGHT) push(ScreenID::APP_LAUNCHER);
    } else if (cur == ScreenID::CONTROL_CENTER && dir == SwipeDir::UP) {
        pop();
    } else if (cur == ScreenID::NOTIFICATIONS && dir == SwipeDir::DOWN) {
        pop();
    }
}
