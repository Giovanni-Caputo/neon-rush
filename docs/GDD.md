# Neon Rush — Game Design Document

## 1. Conceito do jogo

**NEON RUSH** é o nome provisório. Giovanni Caputo, Gabriel e Guilherme desenvolvem um Infinity Runner 3D arcade para Computação Gráfica da UNESP — IBILCE. Uma nave terrestre atravessa uma cidade digital e tenta sobreviver à medida que a distância aumenta. A direção visual combina geometria low-poly, neon, synthwave e cyberpunk. Tron inspira a atmosfera e Subway Surfers inspira o uso de três faixas. A cidade noturna, a silhueta antigravitacional e a pista de três faixas formam a identidade do projeto. Os recursos serão originais ou licenciados.

## 2. Jogabilidade

| Entrada | Ação planejada |
|---|---|
| A ou ← | Faixa à esquerda |
| D ou → | Faixa à direita |
| Enter | Iniciar |
| P | Pausar ou retomar |
| R | Reiniciar |
| Esc | Sair |
| Espaço | Acionar jatos verticais |
| B | Ativar nitro com carga completa. A duração aumenta com as moedas |
| M | Voltar ao menu após a derrota |

O veículo começa na faixa central e faz transições laterais suaves. A distância começa em zero, aumenta durante a corrida e congela na pausa ou na derrota. Uma colisão fatal leva à tela GAME OVER com pontuação final e comandos para reinício e saída. O reinício ocorre na mesma janela e restaura o mundo. A dificuldade pode elevar a velocidade e variar combinações de obstáculos respeitando o tempo de reação e de troca de faixa.

## 3. Elementos do jogo

- Veículo antigravitacional de silhueta reconhecível e detalhes ciano.
- Pista de três faixas com linhas neon em movimento, piso fixo e prédios laterais reaproveitados.
- Barreiras e blocos de energia com volumes 3D distinguíveis à distância. Portões são candidatos a uma segunda variedade.
- Paleta inicial com fundo #080919, pista #161627, ciano #00E5FF, roxo #8B5CF6, magenta #FF2BD6, perigo #FF405C e colecionáveis opcionais #FFD54A.

## 4. Planejamento técnico

C++17, OpenGL compatível com as aulas, FreeGLUT, GLU, Git, Windows e MSYS2 UCRT64. O grupo implementará primitivas, modelagem, transformações, câmera, perspectiva, viewport, animação, interpolação e apresentação dos quadros. O cenário tem piso fixo, marcações em movimento e prédios reaproveitados. A lógica de jogo e AABB fica independente do contexto OpenGL. Consulte [arquitetura](ARQUITETURA.md) e [conceitos de CG](CONCEITOS_CG.md).

## 5. Escopo e prioridades

| Estado | Conteúdo |
|---|---|
| Implementado | Cena 3D, três faixas, obstáculos simples, duplos e elevados, faixa livre sinalizada, AABB contínua, pontos por distância e moedas, recorde da sessão, menu, pausa, derrota e reinício |
| Implementado | Jatos verticais e nitro com quatro coletas de 25%, duração base de quatro segundos e um segundo adicional por 25 moedas |
| Implementado | Trilha opcional no Windows e nível medido por quilômetro |
| Opcional | Recorde persistente, efeitos sonoros, iluminação avançada e modularização do piso |

## 6. Preparação da apresentação final

A apresentação abordará conceito, controles, arquitetura, técnicas gráficas, cenário infinito, geração e colisões. O grupo explicará decisões próprias e demonstrará uma partida, incluindo derrota e reinício. A apresentação está marcada para 07/01 às 14h. O briefing inicial registra a submissão em 16/12/2026 às 23h59. Conferir o prazo vigente no Classroom. Um integrante envia o código-fonte ou ZIP, o executável e os slides e identifica os demais. O GDD é opcional na submissão. Consulte o [roteiro inicial](APRESENTACAO.md).
