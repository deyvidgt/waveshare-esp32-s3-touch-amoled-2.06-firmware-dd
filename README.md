# Smartwatch_OS V6

Firmware para o smartwatch **Waveshare ESP32-S3-Touch-AMOLED-2.06** (SKU 31957).

> **Status:** a compilação completa depende de bibliotecas que ainda não foram instaladas no ambiente de teste
> (ESP8266Audio, NimBLE-Arduino, ArduinoJson). **Nada foi testado na placa.** Veja [STATUS_IMPLEMENTACAO.md](STATUS_IMPLEMENTACAO.md).

## Hardware
- ESP32-S3R8, 240 MHz, PSRAM OPI, 16 MB de flash (confirmar na placa).
- Display AMOLED CO5300 410x502 (QSPI), touch FT3168, PMIC AXP2101, RTC PCF85063, IMU QMI8658, codec ES8311, amplificador, cartão microSD.
- Pinagem e endereços I2C em [DOCUMENTACAO_HARDWARE.md](DOCUMENTACAO_HARDWARE.md).

## Recursos novos nesta versão
- **Player de MP3** (cartão microSD, arquivos .mp3 na raiz): play, pausa, anterior, próxima, parar e avanço automático.
- **Scanner I2C**: varre o barramento e identifica os dispositivos conhecidos (PMIC, toque, RTC, IMU, codec).
- **Arquivos**: lista os .mp3 do cartão microSD (mostra "cartão não encontrado" quando não há cartão).
- **Simon**: jogo de memória de sequências, nos Jogos.
- **Desenho**: canvas de toque com cor e limpar.
- **Perfil**: nome, idade, peso e altura, usados nas estimativas de calorias e distância.

## O que NÃO funciona nesta versão
- **Vídeo**: sem decodificador. O app mostra "indisponível".
- **Envio de SOS ao celular**: não implementado. O SOS toca o alarme local e diz claramente que não transmitiu.
- **Bluetooth**: o servidor BLE existe no código, mas o envio de dados não está implementado.
- **Galeria**: implementada para arquivos `.bmp` (24 ou 32 bits, sem compressão, até 800 px) na raiz do cartão SD. Não lê JPG/PNG. Não testada na placa.
- **Espectro e gravador de voz**: precisam do microfone ES7210 (detectado no barramento, endereço 0x40), mas não há driver de captura. Mostram aviso, sem dados falsos.
- **Câmera, MIDI e GPS**: a placa não tem esses componentes (MIDI não foi implementado). Mostram aviso.
- **Vibração**: desativada por padrão (`ENABLE_VIBRATION=0`), porque o pino 47 não foi confirmado no esquema da placa.

## Compilação
1. Abra a pasta no VS Code com PlatformIO (o `platformio.ini` já lista as dependências) ou na Arduino IDE.
2. Dependências (`lib_deps`):
   - GFX Library for Arduino (1.7.0 ou superior)
   - XPowersLib (0.2.6 ou superior)
   - NimBLE-Arduino (2.3.6 ou superior)
   - ESP8266Audio (1.9.7 ou superior), usada pelo player de MP3
3. Placa: ESP32S3 Dev Module, PSRAM OPI, USB CDC On Boot Enabled.
4. Compile e grave. Veja [BUILD_E_TESTES.md](BUILD_E_TESTES.md) para o checklist de teste.

## Documentação
- [Status de implementação](STATUS_IMPLEMENTACAO.md)
- [Hardware](DOCUMENTACAO_HARDWARE.md)
- [BLE](DOCUMENTACAO_BLE.md)
- [Build e testes](BUILD_E_TESTES.md)

## Energia (V7)
O que mudou:
- **Sono leve**: com a tela apagada, o aparelho dorme entre as amostras do IMU (20 ms). Com a tela acesa e parada, dorme 50 ms. Acorda por toque (INT do FT3168, GPIO 38), botão BOOT (GPIO 0) ou timer.
- **Não dorme** com alarme, cronômetro, temporizador, MP3, toast, animação, Wi-Fi ligado ou BLE ligado. Com Wi-Fi ou BLE ligados, o consumo volta ao de antes.
- **Padrões novos**: brilho 50% (antes 70%) e tela apaga em 10 s (antes 15 s). Podem ser mudados em Ajustes > Tela.

Limites conhecidos:
- O sono leve não foi medido na placa. O ganho real precisa de medição (ver abaixo).
- Durante o sono, o USB-serial pode cair. Não é problema de uso normal.
- Acordar pelo botão PWR (PMIC) não é possível sem ligar o pino de IRQ do AXP2101; só BOOT acorda por botão.

Como medir (sem isso, não há número de autonomia):
1. Carregue o aparelho até 100%. Deixe a tela apagada e sem apps abertos por 1 hora. Anote a porcentagem inicial e final (Ajustes ou app Sistema) e a voltagem da bateria.
2. Repita com a versão anterior (V6) para comparar.
3. Repita com a tela acesa e parada no mostrador.
