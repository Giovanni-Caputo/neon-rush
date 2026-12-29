# Comparação da Corrida Lunar

Foram comparados o ZIP Final de referência de 11/12, a release pública anterior de 10/12 e a reconstrução compilada a partir deste repositório. O fonte exato do ZIP Final de referência ficou indisponível. Os símbolos e as constantes presentes no executável orientaram a reimplementação e a comparação com as partidas observadas.

| Aspecto | Release de 10/12 | Final de referência | Reconstrução |
|---|---|---|---|
| Menu e HUD | Texto simples sobre a cena | Menu por setas e Enter, HUD em painéis, placar final e recorde da sessão | Mesmo fluxo e campos principais, com desenho próprio |
| Pontos | Distância e pontos de moedas separados | Soma dos metros inteiros e 100 por moeda | Mesma regra. A rota de teste pela direita terminou em 250 pontos, 150 m e uma moeda nos dois executáveis |
| Progressão | Nível a cada 90 m | Nível a cada 1 km e velocidade gradual | Limiar e curva gradual conferidos com as constantes do binário. Limiares e valores de referência cobertos em testes |
| Obstáculos | Paredes simples e duplas | Primeira parede no centro, travessas elevadas e fileiras duplas | Sequência de tipos e aberturas reconstruída. A primeira colisão sem desvio deu 78 pontos e 78 m em ambos |
| Nitro | Quatro segundos fixos | Quatro segundos iniciais, mais um por 25 moedas | Mesma regra nos testes. Aceleração da passagem sinalizada foi aproximada. O teste com nitro carregado durante uma corrida longa permanece pendente |
| Áudio | Sem trilha | Trilha de Janevo e efeitos próprios | Mesmo WAV byte a byte e opção de música testada no menu. Efeitos e mixagem do Final não foram reproduzidos |
| Visual | Cidade e lua, sem letreiros | Letreiros em katakana, janelas em pequenos blocos e aviso breve de colisão | Letreiros HOTEL em caracteres latinos, fachadas simplificadas e tela de fim imediata |

## Validação

- Compilação nativa UCRT64 e testes de colisão contínua, geração, reinício, progressão, nitro e pontuação.
- Ambos os executáveis foram abertos no Windows. No ZIP reconstruído extraído, foram verificados menu, alternância de música, início, pausa, reinício, coleta de uma moeda, fim da corrida e retorno ao menu com recorde da sessão.
- As rotas de teste foram ficar no centro desde o início e entrar na faixa direita após iniciar. A igualdade desses resultados não confirma todos os padrões, tempos ou estados numa partida longa.

## Refinamentos possíveis

Reproduzir o aviso antes do fim da corrida, aproximar o desenho dos letreiros e janelas e ajustar a aceleração das faixas sinalizadas mediante partidas no original. A mixagem e os efeitos sonoros do Final exigem o fonte original ou efeitos substitutos. Validar uma corrida com troca de nível e nitro carregado e testar o pacote em outro computador antes da apresentação.
