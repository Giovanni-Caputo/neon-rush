# Validação

## Executado em 30/11/2026

| Comando | Resultado |
|---|---|
| `wsl -- make clean` e `wsl -- make -j2 test` | Compilação e testes aprovados no Ubuntu 24.04 via WSL com GCC 13.3. O Make avisou sobre a diferença de relógio no volume Windows. |
| `make clean` e `make -j2 test` em cópia temporária no volume Linux | Compilação limpa e mesmos testes aprovados sem aviso de relógio. |
| `make app` | Interrupção esperada com diagnóstico de `src/main.cpp` pendente. |
| `git check-ignore build/neon_tests.exe` | Artefato de teste ignorado pelo Git. |

AABB cobre separação completa, sobreposição, toque de face e vértice, contenção de caixa menor, coordenadas negativas e separação isolada em X, Y e Z. A lógica auxiliar cobre menu inicial, início, comandos fora de contexto, pausa e retomada, colisão fatal, regras de pontuação, resultado do reinício e solicitação de saída. A integração do reset do mundo pertence aos testes da versão jogável.

## Aceitação pendente

| Caso | Procedimento e resultado esperado |
|---|---|
| Inicialização e encerramento | Abrir e fechar por Esc e pelo botão da janela em execuções distintas. A janela abre uma vez, desaparece e o processo encerra. |
| Controles e faixas | Pressionar A/D e setas, segurar e repetir com liberações. Observar uma ação por pressão, deslocamento suave e limites nas três faixas. |
| Pausa, pontuação e reinício | Comparar posições e pontuação antes e depois da pausa. Retomar sem salto de tempo. Colidir, conferir pontuação final e reiniciar na mesma janela com mundo e distância restaurados. |
| Colisão integrada | Testar contato, passagem em faixa vizinha, troca lateral e obstáculo estreito na velocidade máxima. |
| Geração e dificuldade | Repetir sementes registradas, inclusive perto da velocidade máxima. Confirmar rota alcançável com tempo de reação e travessia. |
| Mundo contínuo e memória | Observar junções em ciclos de reciclagem e acompanhar quantidade de entidades e memória por 20 minutos. Verificar continuidade e ausência de crescimento persistente. |
| Redimensionamento | Alterar proporção, minimizar e restaurar. A perspectiva preserva proporção e o loop continua. |
| Windows e distribuição | Executar `make test` e `make app` no UCRT64. Validar o pacote em um segundo computador Windows com as DLLs necessárias. |

Os itens da tabela são o plano de aceitação original. A situação atual está na seção de auditoria.

## Fase 2 — auxiliar de colisão

`make -j2 test` passou em uma cópia no volume Linux do WSL. Oito novos casos cobrem atravessamento, simetria, contato no fim do passo, contato fora do passo, velocidade relativa nula, faixa vizinha, intervalos de sobreposição disjuntos e sobreposição inicial. A validação em partida segue pendente.

## Auditoria da versão Windows

A tag `windows-x64-2026-12-10` aponta para `8973191`. O ZIP público coincide com o ZIP local e o executável extraído coincide com o binário nativo local. Uma recompilação limpa do commit no UCRT64 passou nos testes e produziu as mesmas seções de código e dados. O pacote abriu com o driver OpenGL da AMD e encerrou pelo X com código 0, com PATH restrito aos diretórios do Windows.

Ainda pendentes em uma partida nativa: comparar travadas com F3, testar o ZIP em outro computador, confirmar Esc e redimensionamento, testar coleta e fim do nitro, pontuação das moedas, reset e rotas no nível 6. O pico de 2,5 s observado no WSL não estabelece o desempenho da versão Windows.

## Corrida Lunar reconstruída

A seção anterior registra a release de 10/12. Os testes da release atual e a comparação com o ZIP Final de referência estão em [COMPARACAO.md](COMPARACAO.md).
