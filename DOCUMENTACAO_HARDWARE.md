# Documentação de hardware

Placa: **Waveshare ESP32-S3-Touch-AMOLED-2.06** (SKU 31957).

## Pinagem
| Periférico | Interface | Pinos |
|---|---|---|
| Display CO5300 | QSPI | SIO0..3 = 4, 5, 6, 7; SCK = 11; CS = 12; RST = 8; TE = 13 |
| Touch FT3168 | I2C | SDA = 15; SCL = 14; INT = 38; RST = 9 |
| PMIC AXP2101 / RTC PCF85063 / IMU QMI8658 | I2C | SDA = 15; SCL = 14 |
| Áudio I2S (ES8311) | I2S | MCLK = 16; BCLK = 41; WS = 45; DOUT = 40; DIN = 42; amplificador (enable) = 46 |
| Cartão microSD | SPI (a confirmar) | MOSI = 1; SCK = 2; MISO = 3; CS = 17 |
| Motor de vibração | GPIO | 47 (**não confirmado**; desativado por padrão) |
| Botão BOOT | GPIO | 0 |

**Atenção:** o firmware de fábrica da Waveshare usa o cartão em modo SDMMC. O código desta versão usa SPI. Confirmar no esquema da placa antes de testar o MP3.

## Endereços I2C
- Codec ES8311: 0x18
- Microfone ES7210: 0x40
- PMIC AXP2101: 0x34
- Touch FT3168: 0x38
- RTC PCF85063: 0x51
- IMU QMI8658: 0x6B (ou 0x6A)

Use o **Scanner I2C** do aparelho para conferir os endereços reais.

## Limitações conhecidas
- Não há GPS nem sensor de frequência cardíaca.
- Orientação do IMU (`IMU_SWAP_XY`, `IMU_SIGN_X`, `IMU_SIGN_Y` em `pins.h`) precisa de calibração na placa.
