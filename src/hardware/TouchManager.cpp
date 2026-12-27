// src/hardware/TouchManager.cpp
#include "TouchManager.h"
#include "../config/PinConfig.h"

bool TouchManager::_initialized = false;
int16_t TouchManager::_lastX = 0;
int16_t TouchManager::_lastY = 0;
bool TouchManager::_pressed = false;

bool TouchManager::begin() {
    Serial.println("[Touch FT3168] Inicializando toque capacitivo...");
    // Configuração do pino de interrupção e reset se necessário
    pinMode(TOUCH_INT_PIN, INPUT_PULLUP);
    pinMode(TOUCH_RST_PIN, OUTPUT);
    digitalWrite(TOUCH_RST_PIN, HIGH);
    delay(10);

    _initialized = true;
    Serial.println("[Touch FT3168] Inicializacao concluida.");
    return true;
}

bool TouchManager::read(int16_t& x, int16_t& y) {
    if (!_initialized) return false;

    // Leitura real via I2C (endereço padrão FT3168: 0x38)
    Wire.beginTransmission(0x38);
    Wire.write(0x02); // Registro de status de toque
    if (Wire.endTransmission(false) == 0 && Wire.requestFrom(0x38, (uint8_t)5) == 5) {
        uint8_t points = Wire.read();
        if (points > 0 && points < 5) {
            uint8_t xH = Wire.read();
            uint8_t xL = Wire.read();
            uint8_t yH = Wire.read();
            uint8_t yL = Wire.read();
            _lastX = ((xH & 0x0F) << 8) | xL;
            _lastY = ((yH & 0x0F) << 8) | yL;
            _pressed = true;
            x = _lastX;
            y = _lastY;
            return true;
        }
    }
    _pressed = false;
    return false;
}

bool TouchManager::isTouched() {
    int16_t tx, ty;
    return read(tx, ty);
}
