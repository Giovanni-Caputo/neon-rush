# Plano de trabalho

O planejamento abaixo registra as etapas iniciais. Para a apresentação de 07/01 às 14h e o checklist de fechamento, consulte [APRESENTACAO.md](APRESENTACAO.md).

| Frente | Responsável | Tarefas e critérios |
|---|---|---|
| 1 — Base gráfica, jogador e câmera | A definir | Criar janela e loop FreeGLUT, integrar perspectiva, câmera e viewport, mapear teclas normais e especiais e implementar transição lateral. Demonstrar A/D e setas, limites de faixa, resize e encerramento por Esc e pelo botão da janela. |
| 2 — Modelagem e cenário | A definir | Modelar manualmente veículo, pista, prédios e obstáculos com primitivas. Escolher dimensões e cores, testar alinhamento dos trechos e reconhecer obstáculos à distância. Manter dimensões de colisão compatíveis com os modelos. |
| 3 — Mecânicas e lógica | A definir | Integrar reciclagem, geração com trajetos viáveis, dificuldade, AABB, estados, placar e reinício. Demonstrar pausa sem acúmulo de tempo, derrota, reinício completo e memória estável. |

Integração e revisão, testes, slides, ensaio e explicação das técnicas são tarefas compartilhadas. Responsáveis a definir em reunião.

## Primeira cena 3D

1. **Frente A.** Implemente `src/main.cpp` com uma janela FreeGLUT, os callbacks e um quadro limpo. Rode `make app`, redimensione e teste o fechamento por Esc e pelo X em execuções separadas.
2. **Frentes A e B.** Conectem `resizeScene` à viewport e à perspectiva, e `drawScene` à câmera e à geometria. Usem uma pista estática de largura 9 e um veículo provisório na faixa central. Confiram o alinhamento, a profundidade e a proporção ao redimensionar.
3. **Frente A.** Conecte A/D e setas à faixa alvo. Interpole o X em função do tempo e passe a posição exibida em `SceneView`. Teste as três faixas e os limites da pista.
4. **Frente C.** Integre `handleMenuAction` e `menuView`. Avance a simulação só em `Playing` e restaure o mundo quando receber `resetWorld`. Comece com um obstáculo em trajetória reta para verificar AABB, derrota, R e M antes de implementar a geração contínua.

| Período de 2026 | Marco proposto |
|---|---|
| 30/11–01/12 | Conceito, estrutura, GDD e interfaces |
| 02–03/12 | Ambiente e base gráfica manual |
| 04–08/12 | Desenvolvimento das três frentes |
| 09–10/12 | Integração e primeira versão jogável |
| 11–13/12 | Correções, visual e dificuldade |
| 14–15/12 | Testes finais, binário Windows, slides e ensaio |
| 16/12 | Revisão e envio até 23h59 |

O repositório local começa em `main`. Após o primeiro commit, usar `develop` para integração e `feature/player-camera`, `feature/scenario-models` e `feature/gameplay` conforme necessário. Manter `main` estável, revisar alterações com o grupo e preferir commits pequenos com mensagens claras.
