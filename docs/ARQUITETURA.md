# Arquitetura

## Referências disponíveis

O briefing colado foi o único material consultado. A pasta inicial estava vazia. As oito aulas, lista e gabarito, PDFs do modelo e planejamento do GDD e os cinco exercícios citados estavam indisponíveis. A estrutura do GDD segue as seis seções transcritas no briefing e será conferida com o PDF quando disponível.

## Módulos e integração

| Módulo | Responsabilidade |
|---|---|
| `config.h` | Centros das faixas, largura, altura do chão, Z do jogador e Z inicial de geração |
| `game` | Estado e distância da partida |
| `ui` | Ações sem dependência de teclas físicas e conteúdo do menu, pausa, HUD e derrota |
| `collision` | Caixas AABB em coordenadas de mundo e teste inclusivo |
| `scene.h` | Vista da cena com posição do veículo, segmentos e caixas dos obstáculos |
| `main`, `player`, `scenario`, `obstacles`, `camera`, `renderer` | Módulos planejados para integração pelo grupo |

Use X lateral, Y vertical e Z de profundidade. A pista ocupa X de −4,5 a 4,5, com centros em −3, 0 e 3. O chão tem Y = 0. O jogador permanece em torno de Z = 0 e obstáculos se aproximam aumentando Z a partir de aproximadamente −80. A câmera deverá ficar atrás e acima, apontando para −Z.

O aplicativo possuirá o estado mutável do veículo, dos segmentos e dos obstáculos. A passagem para `drawScene` usa referências válidas durante a chamada, depois da atualização. `resizeScene` recebe as dimensões da janela. O comprimento dos segmentos será uma constante compartilhada após o grupo definir a unidade visual. Os modelos podem usar dimensões próprias, com caixas de colisão consistentes em espaço de mundo.

## Entrada, tempo e ciclo

1. Mapear Enter, P, R, M e Esc para iniciar, pausar, reiniciar, voltar ao menu após derrota e sair. Tratar A/D e setas por pressão individual, com liberação explícita e bloqueio da repetição automática. Limitar o destino lateral às três faixas.
2. Se `resetWorld` estiver ativo, restaurar faixa central, tempo acumulado, velocidade, pista e obstáculos. Se `exitRequested` estiver ativo, encerrar o único loop de eventos. Conectar o fechamento nativo à mesma política de encerramento.
3. Chamar `FrameClock::tick()` a cada quadro para obter o tempo monotônico em segundos, limitado a 50 ms. Usar esse tempo somente em `Playing` e chamar `reset()` ao iniciar, reiniciar ou retomar. Se o loop usar subpassos fixos, zerar também o acumulador nessas transições.
4. A cada subpasso ativo, atualizar deslocamento lateral, pista e obstáculos. Gerar e remover elementos no momento previsto.
5. Comparar caixas do jogador e dos obstáculos. Em caso fatal, congelar a partida. Registrar a distância dos subpassos concluídos sem colisão, em unidades de mundo.
6. Desenhar cena e HUD da mesma atualização e apresentar o quadro. O redimensionamento atualiza viewport e proporção de perspectiva e trata altura zero.

## Mundo contínuo e dificuldade

Cada trecho representa um intervalo em Z com comprimento fixo. Depois de passar a margem traseira, reutilizar o trecho após a ponta mais distante, preservando continuidade dos intervalos e deslocamento excedente. A margem traseira e a quantidade de trechos devem cobrir o campo de visão. Descartar obstáculos após saírem da área jogável.

Na geração, conservar as faixas alcançáveis até cada janela de passagem, considerando tempo de reação, duração da troca e velocidade futura. Validar o trajeto lateral durante a travessia junto das caixas existentes. Rejeitar configurações sem trajeto alcançável e usar um trecho livre como alternativa. Testar com sementes reproduzíveis e na velocidade máxima.

AABB conta contato exato em face, aresta ou vértice. Cada caixa precisa de limites finitos em ordem crescente. Para reduzir atravessamento, limitar o deslocamento relativo por subpasso em função das menores dimensões relevantes e testar encontros frontais e trocas de faixa no pior caso. Se colisões rasantes ainda escaparem ou o limite ficar caro, considerar AABB varrida entre as poses do subpasso.

## Integração da colisão contínua

Crie `Run` com uma semente e passe `obstacleBoxes()` para `SceneView`. Encaminhe as teclas de menu a `handleAction` e, ao receber `resetWorld`, restaure jogador, pista e relógio. Use `menuView(run.game())` para obter os textos do HUD. Em cada subpasso ativo, calcule a caixa inicial do jogador e o deslocamento proposto. Chame `step(velocidade * dt, caixa, deslocamento)` e aplique a pose e o avanço da pista somente quando o retorno for `true`. A partida atualiza os obstáculos e a pontuação internamente e registra a derrota em caso de contato.

Cada fileira inicial ocupa uma faixa, sorteada com semente reproduzível. O espaçamento é de 24 unidades. Ajuste a velocidade máxima após medir a troca de faixa no protótipo.

`overlapsDuringStep` recebe as duas caixas no início do mesmo subpasso e o deslocamento total de cada uma. As caixas devem ter dimensões fixas e deslocamentos finitos e lineares ao longo do subpasso. A função cruza os intervalos de sobreposição dos três eixos com o intervalo normalizado de 0 a 1 e inclui contato nos extremos. Use a posição interpolada do veículo como origem da caixa. Teste antes de remover ou reciclar entidades e trate cada reciclagem como uma nova entidade para efeito da consulta. Se o trajeto muda de direção dentro do passo, consulte cada trecho linear separadamente.
