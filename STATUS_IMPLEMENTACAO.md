# Status de implementação

Legenda: **Feito** = código escrito e revisado; **Não verificado** = não compilado com todas as dependências ou não testado; **Não implementado** = não existe no código; **Simulado** = mostra dados falsos (não deve ser usado como funcional).

## Núcleo e interface
| Item | Status |
|---|---|
| Telas, pilha de navegação, gestos | Feito, não verificado na placa |
| Buffer gráfico (PSRAM) | Feito, não verificado na placa |

## Hardware (`src/device/`, `src/hardware/`)
| Item | Status |
|---|---|
| Display CO5300 (QSPI) | Feito, não verificado na placa |
| Touch FT3168 | Feito, não verificado na placa |
| RTC PCF85063 | Feito, não verificado na placa |
| IMU QMI8658 | Leitura feita; passos por detector de picos, **sem calibração** |
| PMIC AXP2101 | Feito, não verificado na placa |
| Codec ES8311 (áudio de saída) | Feito, não verificado na placa |
| Captura de microfone (ES7210/I2S) | **Não implementado** |
| Vibração | Desativada por padrão; GPIO 47/motor ainda não confirmados |

## Conectividade (BLE/Wi-Fi/OTA na HAL V5 em `src/device/`)
| Item | Status |
|---|---|
| Wi-Fi e NTP | Feito, não verificado na placa |
| OTA | Feito, não verificado na placa |
| BLE UART (HAL V5) | Implementado no HAL com NimBLE-Arduino 2.x, RX/TX NUS e fila FreeRTOS; **não verificado em build/placa**. Sem companion app próprio. |
| Envio de SOS | **Não implementado no firmware V5** |

## Aplicativos
| App | Status |
|---|---|
| Relógio (mostradores) | Feito, não verificado |
| Alarmes, cronômetro, timer | Feito, não verificado |
| Calculadora, conversor, gerador de senhas, lanterna | Feito, não verificado |
| Jogos clássicos | Feito, não verificado |
| SOS | **Não integrado ao firmware V5**; o app SOS existente pertence à arquitetura experimental anterior e não entra no build oficial. |
| Localização | **Indisponível** (sem GPS e sem fonte real) |
| Analisador de espectro | **Não implementado** (captura de áudio ausente) |
| Rastreador de satélites | **Simulado** (visual, rotulado) |
| Gravador de voz | **Não implementado** (sem captura) |
| Música | Estrutura inicial, sem reprodução |
| Câmera remota | Depende de app companion inexistente |
| GPIO / MIDI | Não verificado |

## Dependências para compilar
- O build oficial PlatformIO usa GFX Library for Arduino, XPowersLib e NimBLE-Arduino 2.x (declaradas em `platformio.ini`).
- A arquitetura experimental anterior contém outras dependências e não entra no build oficial.
- Nenhuma compilação completa foi executada neste ambiente; o build ainda precisa ser confirmado com PlatformIO.

## Próximos passos
1. Executar `pio run` e corrigir qualquer incompatibilidade de versão/biblioteca.
2. Testar BLE UART com cliente BLE e depois com companion app.
3. Testar na placa: display, touch, RTC, PMIC, IMU, áudio, Wi-Fi, OTA e persistência.
4. Calibrar passos e orientação do IMU.
5. Implementar SOS apenas com app companion e confirmação de entrega; não apresentar como serviço de emergência antes disso.
