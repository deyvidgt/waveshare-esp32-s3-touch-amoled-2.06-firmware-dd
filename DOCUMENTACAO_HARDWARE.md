# Documentação de hardware

Placa: **Waveshare ESP32-S3-Touch-AMOLED-2.06** (SKU 31957).

## Pinagem (conferir com o exemplo oficial da Waveshare)
| Periférico | Interface | Pinos |
|---|---|---|
| Display CO5300 | QSPI | SIO0..3 = 4, 5, 6, 7; SCK = 11; CS = 12; RST = 8; TE = 13 |
| Touch FT3168 | I2C | SDA = 15; SCL = 14; INT = 38; RST = 9 |
| PMIC AXP2101 | I2C | SDA = 15; SCL = 14 |
| RTC PCF85063 | I2C | SDA = 15; SCL = 14 |
| IMU QMI8658 | I2C | SDA = 15; SCL = 14 |
| Áudio I2S (ES8311) | I2S | MCLK = 16; BCLK = 41; WS = 45; DOUT = 40; DIN = 42; amplificador = 46 |
| microSD | SPI (confirmar: o firmware de fábrica usa SDMMC) | MOSI = 1; SCK = 2; MISO = 3; CS = 17 |
| Botão BOOT | GPIO | 0 |

## Endereços I2C
- Touch FT3168: 0x38
- PMIC AXP2101: 0x34
- RTC PCF85063: 0x51
- IMU QMI8658: 0x6B (ou 0x6A)
- Codec ES8311: 0x18

## Limitações conhecidas
- Não há GPS nem sensor de frequência cardíaca nesta placa.
- Motor de vibração/pino GPIO 47 não está confirmado no esquema desta revisão; firmware mantém a vibração desativada por padrão (`ENABLE_VIBRATION=0`).
- Orientação do IMU (`IMU_SWAP_XY`, `IMU_SIGN_X`, `IMU_SIGN_Y` em `pins.h`) precisa de calibração na placa.
