# Build e testes de bancada

## Ambiente suportado
- PlatformIO (ver `platformio.ini`).
- Placa selecionada: ESP32-S3 Dev Module compatível com Waveshare ESP32-S3-Touch-AMOLED-2.06 SKU 31957.
- Arduino-ESP32 3.3.x ou superior; PSRAM OPI; flash 16 MB.
- Monitor serial: 115200 baud.

## Compilar e gravar
```bash
pio run
pio run -t upload
pio device monitor -b 115200
```

Se a placa não iniciar, confirme primeiro a seleção da placa, PSRAM OPI, modo USB CDC e partição de 16 MB. Não altere a tabela de partições sem confirmar o tamanho real da flash.

## Sequência de validação
1. **Build:** sem erros; guardar o log completo e o tamanho de flash/RAM.
2. **Boot:** conferir PSRAM e painel CO5300; nenhum periférico secundário deve impedir o boot da interface.
3. **Display:** verificar cores, brilho e atualização contínua.
4. **Touch:** testar toque, arraste e bordas.
5. **RTC:** acertar a hora via NTP ou celular; reiniciar e conferir persistência. Se `timeValid()` for falso, a data não deve ser considerada real.
6. **IMU:** conferir leitura e orientação; caminhar uma distância conhecida para calibrar passos.
7. **PMIC:** conferir percentual, tensão, carregamento e USB conectado.
8. **Áudio:** conferir tom audível em volume baixo e alto.
9. **Wi-Fi/NTP:** conectar, sincronizar hora e testar previsão do tempo com TLS válido.
10. **BLE:** ativar nas configurações; conectar a `Smartwatch_OS`; subscrever TX (`...0003`); escrever no RX (`...0002`); conferir logs e recebimento.
11. **OTA:** testar somente em rede confiável, com senha configurada.
12. **Persistência:** salvar configurações/alarmes, reiniciar e conferir.

## Recursos que continuam bloqueados/incompletos
- SOS não é serviço de emergência e não transmite alertas para contatos.
- Captura de microfone, gravador, assistente de voz e espectro não estão implementados no firmware V5.
- Localização GPS não existe na placa documentada.
- Vibração permanece desativada até confirmar motor e pino corretos.
- Rastreador de satélites é somente visual/simulado.

## Registro de resultado
Use `NAO TESTADO`, `APROVADO` ou `FALHOU` para cada item. Só altere a documentação para `APROVADO` após teste físico na placa, anexando data, versão do firmware e log relevante.
