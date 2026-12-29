# Documentação BLE

## Estado atual
- `src/connectivity/BLEManager.cpp` usa **NimBLE-Arduino** e anuncia o nome `SmartwatchPro_BLE`.
- **Não há envio de dados** para o celular. Recebimento de notificações também não está implementado.
- Por isso, nenhuma função que dependa do celular (SOS, notificações, "Achar celular") é considerada funcional.

## Parâmetros do código
- Serviço: `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` (UUID do padrão Nordic UART)
- Característica: `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` (WRITE e NOTIFY)
- Observação: no padrão NUS, `6E400002` é o RX e `6E400003` é o TX. Conferir antes de criar um app companion.
