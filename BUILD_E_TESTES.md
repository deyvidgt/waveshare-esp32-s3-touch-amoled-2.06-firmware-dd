# Build e testes

## Dependências
- ESP32 core (Espressif) 3.x
- GFX Library for Arduino 1.7.0+
- XPowersLib 0.2.6+
- NimBLE-Arduino 2.3.6+
- ESP8266Audio 1.9.7+

## Checklist de teste na placa
Marque cada item e anote o que aparece no monitor serial (115200 baud).

1. **Boot**: a tela acende e o log mostra `[HW] PMIC=1 touch=1 RTC=1 IMU=1 audio=1`.
2. **Scanner I2C**: abra o app, toque em Escanear. Deve listar, no mínimo, 0x34 (AXP2101), 0x38 (FT3168), 0x51 (PCF85063) e 0x6B (QMI8658).
3. **Cartão SD**: com um microSD contendo .mp3 na raiz, abra Arquivos. O log deve mostrar `[SD] montado`.
4. **MP3**: abra o app MP3, toque em Procurar e depois numa faixa. Confira som, pausa, anterior/próxima e o avanço ao fim da faixa.
5. **Simon**: toque num quadrado para começar e repita a sequência.
6. **Desenho**: desenhe, troque a cor e limpe.
7. **Perfil**: altere nome, idade, peso e altura; reinicie e confira se os valores permaneceram.

Reporte falhas com a linha do monitor serial correspondente.
