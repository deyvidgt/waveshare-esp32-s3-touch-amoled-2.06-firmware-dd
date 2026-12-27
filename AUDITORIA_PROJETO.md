# Auditoria do projeto

Esta auditoria foi refeita com base no código, não nos textos anteriores. Antes, vários itens estavam marcados como "completo" ou "pronto" sem terem sido testados, e alguns eram simulados.

| Aplicativo | Estado real | Problema encontrado | Ação |
|---|---|---|---|
| Relógio / mostradores | Feito, não verificado | Telemetria padrão marcava BLE conectado | Corrigido: padrão `false` |
| Alarmes, cronômetro, timer | Feito, não verificado | — | Testar na placa |
| Calculadora, conversor, lanterna, gerador de senhas | Feito, não verificado | — | Testar na placa |
| Atividade (passos) | Parcial | Passos vinham de `random()` | Corrigido: detector de picos no IMU, sem calibração |
| SOS (app legado) | Não integrado ao V5 | App existe em `src/apps/`, mas o firmware ativo não o compila | Marcado como indisponível; sem transmissão de emergência |
| Localização | Indisponível | Coordenadas inventadas com `esp_random()` | Corrigido: mostra "indisponível" |
| Analisador de espectro | Não implementado | Barras aleatórias | Corrigido: aviso de captura não implementada |
| Rastreador de satélites | Simulado | Posições falsas | Rotulado como simulação |
| Gravador de voz / assistente | Não implementado | Gravava ruído aleatório | Corrigido: nenhum dado gravado |
| Música | Estrutura inicial | Docs diziam "parcial" sem player | Mantido como não funcional |
| Câmera remota | Depende de app inexistente | — | Documentado |
| Jogos | Feito, não verificado | — | Testar na placa |
| Galeria, gerenciador de arquivos | Não verificado | Depende de sistema de arquivos montado | Testar com cartão |
| Controle GPIO, MIDI | Não verificado | — | Testar |

## Conclusão
O firmware V5 tem uma base funcional em software, mas nenhum recurso foi confirmado na placa nesta revisão. As simulações mais perigosas (SOS, localização, áudio) foram removidas ou rotuladas. O BLE UART foi integrado à HAL e aguarda teste físico. O build PlatformIO seleciona explicitamente os arquivos V5 e declara as dependências necessárias.


## Revisão adicional desta entrega
- BLE UART foi integrado diretamente à HAL V5 com NimBLE-Arduino 2.x, característica RX `...0002`, TX `...0003` e fila de mensagens.
- Build PlatformIO foi adicionado para compilar somente a arquitetura V5; módulos anteriores em `src/apps/`, `src/hardware/`, `src/connectivity/`, `src/ui/` e `src/system/` permanecem experimentais e fora do firmware ativo.
- GPIO 47 para vibração foi desativado até confirmação elétrica.
- Nenhuma compilação nem teste físico foi possível neste ambiente.
