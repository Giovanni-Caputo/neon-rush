# Registro de contribuições de IA

| Data | Contribuição | Limite aplicado |
|---|---|---|
| 30/11/2026 | Inspeção da pasta e do ambiente, repositório local, organização, Makefile e documentação | Infraestrutura, planejamento técnico e testes permitidos no briefing |
| 30/11/2026 | Módulo AABB, regras de estado, pontuação, ações e textos de menu e testes unitários | Funções auxiliares independentes de OpenGL |
| 30/11/2026 | Contrato da cena, parâmetros e tarefas de estudo e integração | Interfaces e explicações conceituais para implementação manual pelo grupo |

Os estudantes implementarão janela e callbacks gráficos, renderização, câmera, projeções, transformações, modelagem básica, texturas e animações. Registrar novas contribuições com data, arquivos, finalidade e revisão realizada pelo grupo. Qualquer contribuição cuja permissão seja incerta deve ser discutida antes da implementação.

## Fase 2

Em 30/11/2026, a IA implementou e testou a detecção contínua por AABB em `include/collision.h`, `src/collision.cpp` e `tests/test_core.cpp`. A detecção de colisão é uma função auxiliar expressamente permitida pelo briefing. A conexão com as poses do jogador e dos obstáculos cabe ao grupo.

Em 30/11/2026, a IA acrescentou a ação auxiliar de retorno ao menu após a derrota, testes da transição e a sequência de integração da primeira cena. O mapeamento da tecla M no FreeGLUT cabe ao grupo.

Em 30/11/2026, a IA acrescentou um relógio auxiliar C++17 para limitar o tempo de quadro e testou o comportamento em atrasos e retomadas.

Em 10/12/2026, a IA implementou a função auxiliar de geração, avanço, remoção e colisão dos primeiros obstáculos e acrescentou testes. O grupo conecta a posição do veículo, o loop e o desenho dos obstáculos.

Em 10/12/2026, a IA integrou obstáculos, colisão, estados e pontuação no módulo `Run` e testou uma partida simulada em C++.

A IA criou um protótipo auxiliar em terminal para testar controles, dificuldade e o ciclo de partida antes da integração da cena em OpenGL pelo grupo.

A IA conectou os callbacks da janela ao contrato da cena e forneceu os dados iniciais para a pista e o carro. O grupo implementa viewport, projeção, câmera e geometria em `src/scene.cpp`.

A pedido de Giovanni, a IA criou a cena 3D de referência para teste local, com viewport, perspectiva, câmera, pista, modelo provisório do carro e controles por faixa. O trabalho da disciplina reserva a implementação dos conceitos gráficos aos estudantes.
