# Neon Rush

Infinity Runner 3D de Computação Gráfica da UNESP — IBILCE, 2026/2. Integrantes: Giovanni Caputo, Gabriel e Guilherme. Professor: Leonardo Henrique da Costa Longo. Apresentação em 07/01 às 14h. O briefing inicial registra submissão em 16/12/2026 às 23h59. Confirme o prazo vigente no Classroom.

A release **Corrida Lunar (Reconstrução)** foi recompilada com o código deste repositório, usando como referência o ZIP Final anterior. O [comparativo](docs/COMPARACAO.md) registra os testes lado a lado e as diferenças observadas.

O placar soma um ponto por metro e 100 por moeda dourada. A velocidade cresce gradualmente e o nível sobe a cada quilômetro. **Espaço** aciona os jatos para passar sobre barreiras vermelhas. Passe por baixo das travessas amarelas, desvie das paredes altas violetas e siga a abertura marcada nas fileiras duplas.

Cada cristal ciano carrega 25% do nitro. Com a carga completa, pressione **B** para ganhar aceleração e invulnerabilidade. A duração inicial é de quatro segundos e aumenta um segundo a cada 25 moedas na mesma corrida. O carro pisca nos dois segundos finais. O recorde permanece enquanto o jogo estiver aberto.

**F3** mostra o tempo entre quadros, o maior intervalo observado e o tempo gasto nas chamadas de desenho e troca de buffers. **F4** alterna os detalhes dos prédios e reinicia a medição do pico.

## Compilação e testes

### Windows nativo

Baixe o [ZIP da versão reconstruída](https://github.com/Giovanni-Caputo/neon-rush/releases/download/final-reconstruido/NeonRush-Windows-x64-Reconstruido.zip), extraia a pasta inteira e abra `NeonRush.exe`. Mantenha as DLLs e `trilha.wav` ao lado do executável. Use as setas verticais e Enter no menu, A/D ou setas laterais na pista e P para pausar.

A trilha *On Synthwave*, de Janevo, é a mesma faixa em loop do ZIP Final de referência. O arquivo de licença acompanha o pacote. Ao compilar do fonte, copie `trilha.wav` do pacote do jogo para o diretório do executável se quiser ouvir a trilha.

Para compilar a partir do código no terminal **MSYS2 UCRT64**, dentro da pasta do projeto:

```bash
pacman -S --needed make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
make BUILD=build/windows app test
./build/windows/NeonRush.exe
```

O diretório `build/windows` separa os objetos nativos dos gerados no WSL.

### Protótipo jogável no terminal

Na pasta do projeto, rode `wsl -- make demo` pelo PowerShell com GCC e Make instalados no WSL. Em um terminal Linux ou MSYS2 UCRT64 com essas ferramentas, rode `make demo`.

Use **Enter** para começar, **A/D** para trocar de faixa, **P** para pausar ou retomar, **R** para reiniciar, **M** para voltar ao menu após a derrota e **Q** para sair. O veículo é `@` e os obstáculos são `X`. O protótipo em texto usa a lógica em C++ do jogo e permite testar a dificuldade, a colisão e o fluxo da partida antes da integração 3D.

No terminal **MSYS2 UCRT64** do Windows, a partir da pasta do projeto:

```bash
pacman -S --needed make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
make test
```

Use GCC/G++ do UCRT64 no terminal integrado do VS Code. A compilação de testes usa C++17 e os avisos `-Wall -Wextra -Wpedantic`. Ela independe das bibliotecas gráficas e também pode ser executada com `wsl -- make test` a partir do PowerShell, com GCC e Make instalados no Ubuntu.

Para testar a partida 3D, use `make app` no UCRT64 e execute `./build/NeonRush.exe`. No PowerShell com WSL gráfico e as bibliotecas de desenvolvimento FreeGLUT e GLU, use `wsl -- make app "OPENGL_LIBS=-lglut -lGLU -lGL"` e depois `wsl -- ./build/NeonRush.exe`. Pressione Enter para jogar, A/D ou setas para desviar, P para pausar, R para reiniciar, M para voltar ao menu após a derrota e Esc para sair.

Para distribuir a versão Windows, inspecione `objdump -p build/NeonRush.exe | grep 'DLL Name'` e repita para as DLLs do UCRT64 identificadas. Distribua junto do executável as DLLs redistribuíveis efetivamente importadas, incluindo a do FreeGLUT e, se listadas direta ou transitivamente, as do runtime GCC e C++. Use os arquivos do mesmo ambiente UCRT64 e preserve os avisos de licença aplicáveis. OpenGL e GLU do sistema são fornecidos pelo Windows. Valide o pacote em outro computador sem o UCRT64 no PATH.

## Documentação

- [GDD](docs/GDD.md), [arquitetura](docs/ARQUITETURA.md) e [tarefas](docs/TAREFAS.md).
- [Conceitos gráficos](docs/CONCEITOS_CG.md), [testes](docs/TESTES.md), [roteiro](docs/APRESENTACAO.md) e [registro de IA](docs/REGISTRO_IA.md).
