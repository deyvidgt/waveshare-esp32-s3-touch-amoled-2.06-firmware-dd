#ifndef DISPLAY_CONFIG_H
#define DISPLAY_CONFIG_H

#include "BoardConfig.h"
#include "PinConfig.h"

// Configurações do LVGL e Driver CO5300
#define LVGL_TICK_PERIOD_MS 2
#define DISPLAY_BUFFER_SIZE (LCD_WIDTH * 40) // Buffer parcial para otimização de RAM

#endif // DISPLAY_CONFIG_H
