# Smartwatch_OS

Firmware completo e otimizado V5 para o smartwatch **Waveshare ESP32-S3-Touch-AMOLED-2.06** (SKU 31957).

## Hardware Suportado
- ESP32-S3R8, 240 MHz, PSRAM OPI (8MB), 16MB/32MB Flash.
- Display AMOLED CO5300 410x502 (QSPI), Touch FT3168, PMIC AXP2101, RTC PCF85063, IMU QMI8658, Codec de Áudio ES8311, Amplificador NS4150B e **Motor de Vibração (GPIO 47)**.
- Pinagem e endereços I2C em [DOCUMENTACAO_HARDWARE.md](DOCUMENTACAO_HARDWARE.md).

## Destaques da Versão V5
- **14 Mostradores Exclusivos:** Digital, Analógico, Anéis, Modular, Cronógrafo, Neon, Minimalista, Chuva Digital, Por Extenso, Órbitas, Retrô LCD, Binário, Cyberpunk e Sunset Glow.
- **Aplicativos Instalados (24 no total):** Alarmes, Cronômetro, Timer, Atividade, Tempo (com cache offline), Avisos/Notificações (com vibração), Música, Calendário, Calculadora, Atalho de Jogos, Lanterna, Foco, Respirar, Nível, Mundo, Achar Celular, Senhas, Conversor, Satélites, Arquivos, Vídeo, GPIO, Sobre e Ajustes.
- **Jogos Instalados (10 no total):** 2048, Cobrinha, Tijolos, Pássaro, Memória, Jogo da Velha, Labirinto (com IMU), Reflexo, Dados e Bichinho Virtual.
- **Gerenciamento de Energia Avançado:** Monitoramento real de bateria e carregamento via PMIC AXP2101, com controle dinâmico de brilho e suspensão inteligente (AOD).
- **Módulo de Vibração Ativo:** Vibração física integrada (GPIO 47) para alarmes, toques e notificações recebidas via Bluetooth (BLE).

## Compilação
O projeto utiliza a arquitetura limpa V5 (`Smartwatch_OS.ino`, `src/os/` e `src/device/`).

1. Abra a pasta no VS Code (com PlatformIO) ou na Arduino IDE (selecionando a placa ESP32S3 Dev Module com PSRAM OPI).
2. Dependências necessárias (`lib_deps`):
   - GFX Library for Arduino
   - XPowersLib
   - NimBLE-Arduino
3. Compile e grave na placa.

## Documentação
- [Status de implementação](STATUS_IMPLEMENTACAO.md)
- [Hardware](DOCUMENTACAO_HARDWARE.md)
- [BLE](DOCUMENTACAO_BLE.md)
- [Build e testes](BUILD_E_TESTES.md)
