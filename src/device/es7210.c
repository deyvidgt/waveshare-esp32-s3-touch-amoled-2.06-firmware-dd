#include "es7210.h"
#include "esp32-hal-i2c.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char* TAG = "es7210";
static uint8_t s_addr = 0x40;
static uint8_t s_i2c_num = 0; // I2C port num, usually 0

static bool i2c_write_reg(uint8_t reg, uint8_t val) {
    uint8_t data[2] = {reg, val};
    return i2cWrite(s_i2c_num, s_addr, data, 2, 1000) == 0;
}

static bool i2c_read_reg(uint8_t reg, uint8_t* val) {
    if (i2cWrite(s_i2c_num, s_addr, &reg, 1, 1000) != 0) return false;
    size_t readCount = 0;
    return i2cRead(s_i2c_num, s_addr, val, 1, 1000, &readCount) == 0;
}

bool es7210_init(uint8_t i2c_addr) {
    s_addr = i2c_addr;
    uint8_t chip_id = 0;
    if (!i2c_read_reg(0xFD, &chip_id) && !i2c_read_reg(0x00, &chip_id)) {
        ESP_LOGE(TAG, "ES7210 nao responde no endereco 0x%02X", s_addr);
        return false;
    }
    ESP_LOGI(TAG, "ES7210 detectado em 0x%02X", s_addr);

    // Configuração básica padrão para ADC ES7210 (Reset, Clock e Formato I2S 16-bit/24-bit PCM)
    i2c_write_reg(0x00, 0x80); // Reset chip
    vTaskDelay(pdMS_TO_TICKS(50));
    i2c_write_reg(0x00, 0x01); // Normal mode, power up
    i2c_write_reg(0x01, 0x30); // Clock config: MCLK / SCLK
    i2c_write_reg(0x02, 0x00); // ADC control: normal
    i2c_write_reg(0x04, 0x0A); // I2S format: Philips, 16-bit
    i2c_write_reg(0x11, 0x40); // PGA gain left
    i2c_write_reg(0x12, 0x40); // PGA gain right
    return true;
}

bool es7210_start(uint32_t sample_rate) {
    (void)sample_rate;
    // Habilita ADC / Start streaming
    i2c_write_reg(0x20, 0x01);
    return true;
}

void es7210_stop(void) {
    i2c_write_reg(0x20, 0x00);
}
