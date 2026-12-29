# Apresentação do Neon Rush

**07/01 às 14h** · Computação Gráfica · UNESP — IBILCE

## Revisões antes da entrega

As tarefas abaixo são propostas para o ensaio. Registrem como concluído apenas o que cada integrante executar.

| Integrante | Revisão e teste | Evidência para registrar |
|---|---|---|
| Giovanni | Ensaiar os slides 1 e 2 e pilotar a demo. Conferir abertura do ZIP, controles, salto e o placar de distância e moedas. Reunir os resultados do grupo. | Sequência da demo ensaiada e ocorrências a corrigir. |
| Gabriel | Ler a parte de câmera, projeção, viewport e objetos em [scene.cpp](../src/scene.cpp) e conferir os buffers em [main.cpp](../src/main.cpp). Abrir a mesma versão do ZIP, alargar e estreitar a janela e minimizar e restaurar. Observar proporções, oclusão de objetos e rotação das moedas. | Uma captura em duas proporções ou uma nota com o tamanho das janelas e o que observou. Se notar distorção ou problema na restauração, anotar como reproduzir. |
| Guilherme | Extrair o ZIP em outro Windows, abrir NeonRush.exe e testar Enter, A/D ou setas, a abertura sinalizada numa parede dupla, pausa com P, derrota, reinício com R e encerramento por Esc ou X. Conferir se distância e moedas zeram no reinício. | Máquina usada, versão do ZIP e resultado de cada ação. Se houver travada, anotar o pico em F3 e em que momento ocorreu. |

Se o tempo permitir, Guilherme também testa o nitro. Registrar carga por cristal, ativação com B e o aviso visual antes de acabar. Para cada teste, anotar **passou**, **falhou** ou **pendente**, com uma observação curta. As falas abaixo descrevem o funcionamento do jogo. Resultados de testes entram na apresentação só depois de conferidos.

## Seis slides e falas

**1. Neon Rush**

Giovanni — O Neon Rush é um jogo de corrida infinita em 3D, feito em C++17 e OpenGL. A proposta é atravessar uma cidade lunar e percorrer a maior distância possível enquanto as barreiras se aproximam.

**2. Como se joga**

Giovanni — A/D e as setas trocam de faixa. Espaço aciona os jatos. Cada metro vale um ponto e cada moeda vale 100. Cada cristal dá 25% de carga. Com quatro cristais, B ativa o nitro. Ele começa com quatro segundos e ganha mais um segundo a cada 25 moedas na mesma corrida. Agora o Gabriel vai explicar como o código monta a cena.

**3. Câmera e projeção**

Gabriel — A câmera fica atrás e acima do carro. X representa a lateral, Y é a altura e Z segue a pista. A perspectiva usa uma abertura vertical de 60 graus. No redimensionamento, o jogo atualiza a viewport e a proporção da projeção. O buffer de profundidade resolve o que fica na frente e o double buffering apresenta o quadro pronto.

**4. Modelagem e transformações**

Gabriel — Faces planas, cubos e cilindros compõem a cena. Na moeda, a matriz T × R × S aplica escala e rotação antes de levar o objeto à sua posição na pista. Isso faz a moeda girar em torno do próprio centro. Na demo, reparem também no tamanho aparente das barreiras conforme elas se aproximam.

**5. Movimento e obstáculos**

Guilherme — As marcas da pista se deslocam e os prédios reaparecem ao fundo. O jogo gera fileiras de barreiras a cada 24 metros. Nas duplas, a seta indica a faixa aberta. Nas travessas amarelas, o carro passa por baixo. A velocidade aumenta gradualmente e o nível sobe a cada quilômetro.

**6. Colisão e demonstração**

Guilherme — A colisão usa caixas alinhadas aos eixos e considera o movimento dentro de cada atualização. Se uma barreira atravessar a posição do carro entre dois quadros, o teste ainda consegue detectar a batida. Na demo, o Giovanni vai deixar o carro bater, mostrar o placar final e pressionar R para reiniciar na mesma janela.


## Demonstração ao vivo

Reserve cerca de dois minutos, ajustando ao tempo concedido pelo professor.

1. Antes de apresentar, deixe o ZIP extraído e o jogo aberto no menu no computador da sala. Confira a projeção e as teclas.
2. Giovanni pressiona Enter e passa pelo primeiro obstáculo trocando de faixa. Gabriel comenta como perspectiva, movimento da cena e transformações aparecem na tela.
3. Giovanni mostra uma seta e segue a abertura, se a fileira dupla chegar dentro do tempo. Uma moeda ou um salto também servem para mostrar uma interação.
4. Giovanni deixa o carro colidir. Guilherme explica a derrota, a distância e os pontos finais. Giovanni pressiona R para mostrar que a partida reinicia na mesma janela.
5. O nitro pode ser explicado no slide. Se o grupo quiser mostrar a ativação, use um clipe gravado no ensaio, pois a carga completa exige quatro coletas.
6. Se houver falha ao vivo, use uma captura ou um clipe da versão publicada, se o grupo tiver preparado um.

## Material de entrega

- Código-fonte público. [GitHub](https://github.com/Giovanni-Caputo/neon-rush)
- ZIP Windows x64 da reconstrução com executável, trilha, DLLs, licenças e instruções. [Download](https://github.com/Giovanni-Caputo/neon-rush/releases/download/final-reconstruido/NeonRush-Windows-x64-Reconstruido.zip)
- Seis slides editáveis no Spaces. Exporte em PowerPoint para anexar à submissão e levar uma cópia offline.
- GDD opcional. [GDD.md](GDD.md)

Antes de enviar, confirmar o prazo de submissão no Classroom, testar o ZIP em outro computador, ensaiar a demo e validar com o professor a participação do grupo na implementação dos conceitos gráficos. O roteiro é material de apoio para os três integrantes.
