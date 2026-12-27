// Pinos conforme o exemplo oficial da Waveshare para esta placa.
#pragma once

#define PIN_SDA 15
#define PIN_SCL 14
#define PIN_LCD_CS 12
#define PIN_LCD_SCLK 11
#define PIN_LCD_D0 4
#define PIN_LCD_D1 5
#define PIN_LCD_D2 6
#define PIN_LCD_D3 7
#define PIN_LCD_RST 8
#define PIN_TOUCH_INT 38
#define PIN_TOUCH_RST 9
#define PIN_BOOT 0
#define PIN_I2S_MCLK 16
#define PIN_I2S_BCLK 41
#define PIN_I2S_WS 45
#define PIN_I2S_DOUT 40
#define PIN_I2S_DIN 42
#define PIN_AMP 46
#define PIN_VIB 47

// Orientacao do acelerometro em relacao a tela. CALIBRAR NA PLACA:
// se no app "Nivel" a bolha andar para o lado errado, inverta o sinal ou troque os eixos.
#define IMU_SWAP_XY 0
#define IMU_SIGN_X 1
#define IMU_SIGN_Y 1
