# Status de implementação (V6)

Legenda: **Feito** = código escrito; **Não verificado** = não compilado com todas as dependências nem testado na placa; **Não implementado**; **Indisponível** = mostra aviso honesto.

| Recurso | Status |
|---|---|
| Player de MP3 (SD + ESP8266Audio) | Feito, **não verificado** (biblioteca ausente no ambiente de teste; a API usada é a da ESP8266Audio, a confirmar na compilação) |
| Reamostragem para 16 kHz no player | Feito, qualidade limitada (sem filtro anti-aliasing) |
| Arquivos (lista .mp3 do SD) | Feito, não verificado |
| Scanner I2C | Feito, não verificado (lista endereços reais via `Wire`) |
| Simon (jogo) | Feito, não verificado |
| Desenho | Feito, não verificado |
| Perfil (nome, idade, peso, altura) | Feito, não verificado |
| Vídeo | **Indisponível** (sem decodificador) |
| Sobre | Ligado ao app real (antes abria Arquivos) |
| Galeria (BMP do SD) | **Feito, não testado na placa** |
| Espectro, gravador de voz | **Indisponível** (sem driver do microfone ES7210) |
| Câmera, MIDI | **Indisponível** (sem hardware / não implementado) |
| Envio de SOS | **Não implementado** (alarme local apenas) |
| BLE (envio/recebimento) | **Não implementado** |
| Vibração | Desativada por padrão (pino 47 não confirmado) |

## Verificação feita
- Compilação com as bibliotecas que estão disponíveis no ambiente (core ESP32, GFX, XPowersLib): ver [BUILD_E_TESTES.md](BUILD_E_TESTES.md).
- Bibliotecas ausentes no ambiente de teste (ESP8266Audio, NimBLE-Arduino, ArduinoJson) foram substituídas por cabeçalhos de teste **somente na cópia de compilação**. O projeto entregue não contém esses stubs.

## Próximos passos
1. Instalar as três bibliotecas e compilar para ESP32-S3; registrar tamanho do binário e RAM.
2. Testar na placa: scanner I2C (deve listar 0x18, 0x34, 0x38, 0x51, 0x6B), cartão SD, MP3, Simon, desenho e perfil.
3. Confirmar o pino do motor de vibração antes de habilitar `ENABLE_VIBRATION`.
4. Confirmar se o cartão microSD da placa usa SPI (como está no código) ou SDMMC (como no firmware de fábrica).
