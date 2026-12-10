# Neon Rush

Infinity Runner 3D de Computação Gráfica da UNESP — IBILCE, 2026/2. Integrantes: Giovanni Caputo, Gabriel e Guilherme. Professor: Leonardo Henrique da Costa Longo. Entrega em 16/12/2026 até 23h59, horário de São Paulo.

A versão 3D tem pista de três faixas, obstáculos, colisão e pontuação por distância.

O placar mostra a distância em metros, com uma unidade de pista por metro. A velocidade base sobe a cada 90 m até o nível 6. **Espaço** aciona os jatos verticais para passar sobre as barreiras vermelhas. Desvie pela faixa livre ao ver paredes altas violetas ou fileiras duplas. Colete o cristal dourado para guardar uma carga de nitro e pressione **B** para ganhar três segundos de aceleração e invulnerabilidade. O primeiro cristal está perto dos 188 m. Os seguintes aparecem a cada 288 m.

**F3** mostra o tempo entre quadros e o tempo gasto no desenho e na troca de buffers. **F4** alterna os detalhes dos prédios durante o teste de desempenho.

## Compilação e testes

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
