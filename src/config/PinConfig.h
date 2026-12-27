#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

// --- Display AMOLED 2.06" 410x502 (CO5300 QSPI) ---
#define LCD_QSPI_SIO0     4
#define LCD_QSPI_SIO1     5
#define LCD_QSPI_SIO2     6
#define LCD_QSPI_SIO3     7
#define LCD_QSPI_SCK      11
#define LCD_QSPI_CS       12
#define LCD_RST_PIN       8
#define LCD_TE_PIN        13

// Compatibilidade com nomes antigos
#define LCD_SIO0_PIN      LCD_QSPI_SIO0
#define LCD_SIO1_PIN      LCD_QSPI_SIO1
#define LCD_SIO2_PIN      LCD_QSPI_SIO2
#define LCD_SIO3_PIN      LCD_QSPI_SIO3
#define LCD_SCK_PIN       LCD_QSPI_SCK
#define LCD_CS_PIN        LCD_QSPI_CS

// --- Barramento I2C Compartilhado (Touch, PMU, IMU, RTC, Audio) ---
#define I2C_SDA_PIN       15
#define I2C_SCL_PIN       14

// --- Touch Capacitivo (FT3168) ---
#define TP_INT_PIN        38
#define TP_RST_PIN        9
#define TOUCH_INT_PIN     TP_INT_PIN
#define TOUCH_RST_PIN     TP_RST_PIN

// --- Sensores, PMU & RTC ---
#define IMU_INT1_PIN      21   // QMI8658C
#define RTC_INT_PIN       39   // PCF85063ATL
#define PWR_BTN_PIN       10   // SYS_OUT / PWR
#define BOOT_BTN_PIN      0    // BOOT
#define BTN_PWR_PIN       BOOT_BTN_PIN

// --- Áudio I2S (ES8311 DAC + ES7210 Mic + NS4150B Amp) ---
#define I2S_MCLK_PIN      16
#define I2S_SCLK_PIN      41
#define I2S_LRCK_PIN      45
#define I2S_DSDIN_PIN     40   // Saída para ES8311
#define I2S_ASDOUT_PIN    42   // Entrada do ES7210
#define PA_CTRL_PIN       46   // Enable do Amplificador

// --- Cartão MicroSD (SPI) ---
#define SD_MOSI_PIN       1
#define SD_SCK_PIN        2
#define SD_MISO_PIN       3
#define SD_CS_PIN         17

// --- Motor de vibração ---
// GPIO 47 não está confirmado no esquema da placa; manter desativado até validar o hardware.
// Para habilitar após instalar/confirmar o motor: defina ENABLE_VIBRATION=1 e VIB_PIN correto.
#ifndef ENABLE_VIBRATION
#define ENABLE_VIBRATION 0
#endif
#if ENABLE_VIBRATION
#define VIB_PIN           47
#endif

#endif // PIN_CONFIG_H
