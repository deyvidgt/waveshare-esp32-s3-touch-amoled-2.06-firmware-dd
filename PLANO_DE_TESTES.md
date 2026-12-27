# Plano de testes

Status atual: **nenhum teste na placa foi executado**. Build recomendado e sequência detalhada em [BUILD_E_TESTES.md](BUILD_E_TESTES.md). Os itens abaixo descrevem o que precisa ser feito.

| Recurso | Tipo | Como verificar | Status |
|---|---|---|---|
| Compilação ESP32-S3 | Build | `pio run` usando `platformio.ini` e pioarduino / Arduino-ESP32 3.3.x | **Não executado** |
| Inicialização (serial 115200) | Software/HW | Ver log de boot e status de cada periférico | **Não executado** |
| Display CO5300 | HW | Preencher a tela, ver cores e atualização | **Não executado** |
| Touch FT3168 | HW | Toques e gestos em todas as bordas | **Não executado** |
| RTC PCF85063 | HW | Ler e gravar hora; reiniciar e conferir | **Não executado** |
| IMU QMI8658 | HW | Ver eixos; passos andando 20 passos reais | **Não executado** |
| PMIC AXP2101 | HW | Percentual, tensão e carregamento via USB | **Não executado** |
| Áudio ES8311 | HW | Tom de alerta audível | **Não executado** |
| Wi-Fi e NTP | Rede | Escanear, conectar, sincronizar hora com TLS válido | **Não executado** |
| BLE UART | Rede | Conectar a `Smartwatch_OS`, subscrever TX `...0003`, escrever RX `...0002` | **Código integrado; teste não executado** |
| OTA | Rede | Enviar firmware pela rede com senha | **Não executado** |
| Persistência (`Preferences`) | Armazenamento | Salvar alarmes, reiniciar, conferir | **Não executado** |

## Critérios de aprovação
1. Build sem erro, com dependências documentadas.
2. Todos os periféricos inicializados (log do boot).
3. Nenhum recurso marcado como funcional sem teste registrado.
4. Nenhum dado falso exibido como real.
