# Documentação BLE — firmware V5

## Implementação nesta revisão
- O BLE agora é iniciado pela camada HAL quando a opção Bluetooth está ativada nas configurações (`Settings::ble`).
- Biblioteca: **NimBLE-Arduino 2.x**.
- Nome anunciado: `Smartwatch_OS`.
- Serviço UART: `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`.
- RX (celular → relógio): `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`, propriedades WRITE e WRITE_NR.
- TX (relógio → celular): `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`, propriedade NOTIFY.
- Recebimento passa por uma fila FreeRTOS para não executar o processamento do protocolo dentro do callback BLE.
- O firmware atual processa mensagens compatíveis com o protocolo Gadgetbridge/Bangle.js (`GB(...)`) para notificações, chamadas, estado da música e sincronização de hora.
- O recurso “Achar celular” pode enviar mensagens JSON pelo TX quando acionado pelo sistema.

## Como testar
1. Ative Bluetooth nas configurações do relógio e salve.
2. No celular, abra um cliente BLE genérico (por exemplo, nRF Connect) e conecte a `Smartwatch_OS`.
3. Localize o serviço UART acima e habilite notificações na característica TX (`...0003`).
4. Escreva esta mensagem de teste na característica RX (`...0002`): `GB({"t":"notify","src":"Teste","title":"Teste BLE","body":"Mensagem recebida"})`. O relógio deve criar uma notificação.
5. Confirme no Monitor Serial os eventos de conexão/desconexão e no relógio a atualização correspondente.

## Limitações e segurança
- O BLE GATT está implementado, mas **não existe ainda um aplicativo companion próprio validado**. Um cliente BLE genérico confirma o transporte, não a integração completa com Android/iOS.
- **SOS não está implementado no firmware V5 e não deve ser tratado como serviço de emergência.** Não há confirmação de entrega, envio de SMS, chamada telefônica ou transmissão para contatos.
- O serviço UART não exige pareamento/autenticação nesta revisão. Não envie dados pessoais ou sensíveis por ele em ambientes não confiáveis.
- Notificações BLE dependem de o celular manter a conexão e subscrever TX.
