# Smartwatch_OS

Firmware experimental para o smartwatch **Waveshare ESP32-S3-Touch-AMOLED-2.06** (SKU 31957).

> **Status honesto:** o código ainda **não foi compilado com todas as dependências** neste ambiente
> e **não foi testado na placa**. Vários recursos estavam simulados e foram corrigidos ou marcados
> como indisponíveis. Veja [STATUS_IMPLEMENTACAO.md](STATUS_IMPLEMENTACAO.md) e [BUILD_E_TESTES.md](BUILD_E_TESTES.md).

## Hardware
- ESP32-S3R8, 240 MHz, PSRAM OPI, 16 MB flash (confirmar na placa).
- Display AMOLED CO5300 410x502 (QSPI), touch FT3168, PMIC AXP2101, RTC PCF85063, IMU QMI8658, codec ES8311.
- Pinagem e endereços I2C em [DOCUMENTACAO_HARDWARE.md](DOCUMENTACAO_HARDWARE.md).

## Compilação recomendada (PlatformIO)
O firmware ativo é a arquitetura V5 (`Smartwatch_OS.ino`, `src/os/` e `src/device/`). O projeto inclui também uma arquitetura experimental anterior em `src/apps/`, `src/hardware/`, `src/connectivity/`, `src/ui/` e `src/system/`; esses diretórios não são ligados pelo build oficial.

1. Instale o VS Code e a extensão PlatformIO.
2. Abra a pasta que contém `platformio.ini`.
3. Execute `pio run` para compilar e `pio run -t upload` para gravar.
4. Abra o monitor serial em 115200 baud.

As dependências são declaradas em `platformio.ini`: GFX Library for Arduino, XPowersLib e NimBLE-Arduino 2.x. O ambiente PlatformIO usa a distribuição estável pioarduino para disponibilizar Arduino-ESP32 3.3.x, necessário para a API de certificado TLS embutido usada pelo cliente HTTPS.

Configuração da placa: ESP32-S3, flash 16 MB, PSRAM OPI (`qio_opi`), USB CDC habilitado e partição `default_16MB.csv`. Confirme as características reais da sua placa antes de gravar. A compilação pela Arduino IDE não é o fluxo suportado, pois ela tenta compilar também os módulos legados/experimentais.

## O que funciona (apenas em software, não testado na placa)
- Relógio, alarmes, cronômetro, timer, calculadora, lanterna, gerador de senhas, conversor de unidades.
- Jogos clássicos (2048, cobrinha, tijolos, memória, velha, labirinto, reflexo, dados, bichinho).
- Ajustes e persistência em `Preferences`.

## O que NÃO funciona nesta versão
- **SOS**: não implementado no firmware V5; não usar como função de emergência.
- **Bluetooth**: transporte BLE UART integrado ao HAL V5, ainda não validado na placa nem com app companion próprio.
- **Passos**: contagem por detector de picos no IMU, ainda sem calibração na placa.
- **Localização**: não há GPS na placa e nenhuma fonte real de localização. O app mostra "indisponível".
- **Analisador de espectro**: captura de áudio não implementada.
- **Satélites**: tela de simulação visual, rotulada como tal.
- **Gravador de voz / assistente**: captura do microfone não implementada.
- **Música**: estrutura inicial, sem reprodução real.

## Documentação
- [Status de implementação](STATUS_IMPLEMENTACAO.md)
- [Auditoria](AUDITORIA_PROJETO.md)
- [Plano de testes](PLANO_DE_TESTES.md)
- [Hardware](DOCUMENTACAO_HARDWARE.md)
- [BLE](DOCUMENTACAO_BLE.md)
- [Resumo](RESUMO_FINAL.md)
- [Build e testes de bancada](BUILD_E_TESTES.md)
