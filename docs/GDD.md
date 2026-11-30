# Neon Rush — Game Design Document

## 1. Conceito do jogo

**NEON RUSH** é o nome provisório. Giovanni Caputo, Gabriel e Guilherme desenvolvem um Infinity Runner 3D arcade para Computação Gráfica da UNESP — IBILCE. Uma nave terrestre atravessa uma cidade digital e tenta sobreviver à medida que a distância aumenta. A direção visual combina geometria low-poly, neon, synthwave e cyberpunk. Tron inspira a atmosfera e Subway Surfers inspira o uso de três faixas. A cidade noturna, a silhueta antigravitacional e a pista modular formam a identidade do projeto. Os recursos serão originais ou licenciados.

## 2. Jogabilidade

| Entrada | Ação planejada |
|---|---|
| A ou ← | Faixa à esquerda |
| D ou → | Faixa à direita |
| Enter | Iniciar |
| P | Pausar ou retomar |
| R | Reiniciar |
| Esc | Sair |
| Espaço | Pular, caso entre em uma versão futura |

O veículo começa na faixa central e faz transições laterais suaves. A distância começa em zero, aumenta durante a corrida e congela na pausa ou na derrota. Uma colisão fatal leva à tela GAME OVER com pontuação final e comandos para reinício e saída. O reinício ocorre na mesma janela e restaura o mundo. A dificuldade pode elevar a velocidade e variar combinações de obstáculos respeitando o tempo de reação e de troca de faixa.

## 3. Elementos do jogo

- Veículo antigravitacional de silhueta reconhecível e detalhes ciano.
- Pista de três faixas com segmentos recicláveis, linhas neon e prédios laterais.
- Barreiras e blocos de energia com volumes 3D distinguíveis à distância. Portões são candidatos a uma segunda variedade.
- Paleta inicial com fundo #080919, pista #161627, ciano #00E5FF, roxo #8B5CF6, magenta #FF2BD6, perigo #FF405C e colecionáveis opcionais #FFD54A.

## 4. Planejamento técnico

C++17, OpenGL compatível com as aulas, FreeGLUT, GLU, Git, Windows e MSYS2 UCRT64. O grupo implementará primitivas, modelagem, transformações, câmera, perspectiva, viewport, animação, interpolação e apresentação dos quadros. O cenário terá um conjunto finito de segmentos recicláveis. A lógica de jogo e AABB fica independente do contexto OpenGL. Consulte [arquitetura](ARQUITETURA.md) e [conceitos de CG](CONCEITOS_CG.md).

## 5. Escopo e prioridades

| Estado | Conteúdo |
|---|---|
| Implementado e testado nesta fase | Comparação AABB, regras de estado e pontuação, ações e textos de menu |
| Implementado como contrato | Coordenadas e interfaces da cena |
| Em desenvolvimento | Estrutura e planejamento do projeto |
| Planejado para o MVP | Janela, cena 3D, veículo, três faixas, cenário e obstáculos contínuos, colisão integrada, placar, derrota e reinício |
| Prioridade intermediária | Menu e pausa visíveis, identidade neon, dificuldade progressiva, transição suave e recorde local |
| Opcional após o MVP | Moedas, pulo, power-ups, partículas, iluminação avançada, áudio, modelos mais elaborados e ambientes adicionais |

## 6. Preparação da apresentação final

A apresentação abordará conceito, controles, arquitetura, técnicas gráficas, cenário infinito, geração e colisões. O grupo explicará decisões próprias e demonstrará uma partida, incluindo derrota e reinício. A data da apresentação está pendente. A entrega ocorre no Classroom em 16/12/2026 até 23h59. Um integrante envia o código-fonte ou ZIP, o executável e os slides e identifica os demais. O GDD é opcional na submissão. Consulte o [roteiro inicial](APRESENTACAO.md).
