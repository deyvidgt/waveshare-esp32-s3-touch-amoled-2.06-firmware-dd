# Resumo do estado atual

## O que foi corrigido nesta revisão
- **App SOS legado**: as falsas mensagens de envio foram removidas. Esse app não integra o firmware V5 ativo; SOS continua indisponível e não deve ser usado como função de emergência.
- **Passos**: removido `random()`. Passos vêm de um detector de picos sobre o acelerômetro real (sem calibração).
- **Localização**: removidas as coordenadas inventadas. Mostra "indisponível".
- **Analisador de espectro**: removidas as barras aleatórias. Mostra aviso de captura não implementada.
- **Gravador de voz**: não grava mais ruído aleatório como se fosse áudio.
- **Satélites**: tela rotulada como simulação.
- **Telemetria dos mostradores**: BLE não aparece mais como conectado por padrão.
- **BLE V5**: substituído o stub da HAL por servidor UART BLE com RX/TX NUS e fila de recepção; requer validação com celular.
- **HTTPS**: removida dependência de símbolos de bundle de certificado não fornecidos no projeto; uso da API de bundle embutido do core ESP32 3.3.x.
- **Vibração**: GPIO 47 desativado por padrão porque o pino/motor não está confirmado no hardware.
- **Documentação**: textos que diziam "pronto", "validado" ou "totalmente funcional" foram substituídos pelo estado real.

## O que ainda falta
1. Compilar pelo PlatformIO com Arduino-ESP32 3.3.x ou superior.
2. Validar o BLE UART com celular e desenvolver um companion app próprio.
3. Implementar e testar captura de microfone; não existe ainda driver de captura no firmware V5.
4. Testar tudo na placa.
5. Calibrar passos e eixo do IMU.
6. Não liberar SOS como recurso de emergência até existir um fluxo completo, testado e com confirmação de entrega.

## Estado de compilação
Não há compilação completa registrada nesta revisão: o ambiente de execução não possui PlatformIO nem Arduino CLI. As alterações de código foram revisadas estaticamente; é obrigatório executar `pio run` antes de gravar a placa.
