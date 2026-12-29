# Apresentação do Neon Rush

**07/01 às 14h** · Computação Gráfica · UNESP — IBILCE

## Seis slides e falas

| Slide | Integrante | Fala |
|---|---|---|
| 1. Neon Rush | Giovanni | “O Neon Rush é um infinity runner 3D. Você controla um carro numa cidade lunar e tenta ir o mais longe possível desviando de barreiras.” |
| 2. Como se joga | Giovanni | “A/D e as setas trocam de faixa. Espaço aciona os jatos. A distância aparece em metros e cada moeda vale 100 pontos. Quatro cristais enchem o nitro, que é ativado com B.” |
| 3. Câmera e projeção | Gabriel | “A câmera fica atrás e acima do carro. A perspectiva dá profundidade, e a viewport acompanha o tamanho da janela. Usamos o depth buffer para oclusão e o double buffering para apresentar o quadro.” |
| 4. Modelagem e transformações | Gabriel | “Faces planas, cubos e cilindros compõem a cena. A translação posiciona os objetos, a escala define o tamanho e a rotação aparece nas moedas. A pilha de matrizes isola as transformações de cada objeto.” |
| 5. Movimento e obstáculos | Guilherme | “As marcações se deslocam e os prédios se repetem. As barreiras surgem no fundo e são removidas depois de passar. A seta verde indica a abertura na parede dupla. A velocidade aumenta a cada 90 metros até o nível seis.” |
| 6. Colisão e demonstração | Guilherme | “As caixas AABB permitem verificar se o carro e a barreira se encontram durante um passo. A colisão encerra a partida, salvo com o nitro ativo. Agora vamos ver uma corrida e reiniciar na mesma janela.” |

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
- ZIP Windows x64 com executável, DLLs, licenças e instruções. [Download](https://github.com/Giovanni-Caputo/neon-rush/releases/download/windows-x64-2026-12-10/NeonRush-Windows-x64.zip)
- Seis slides editáveis no Spaces. Exporte em PowerPoint para anexar à submissão e levar uma cópia offline.
- GDD opcional. [GDD.md](GDD.md)

Antes de enviar, confirmar o prazo de submissão no Classroom, testar o ZIP em outro computador, ensaiar a demo e validar com o professor a participação do grupo na implementação dos conceitos gráficos. O roteiro é material de apoio para os três integrantes.
