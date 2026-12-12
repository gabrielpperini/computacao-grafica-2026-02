# Computação Gráfica e Visualização I (INF01047) - INF/UFRGS

Este repositório contém o código base para o trabalho final. O enunciado completo do trabalho final está no Moodle:

https://moodle.ufrgs.br/mod/assign/view.php?id=6302370

- **Aluno 1 - Nome**: `Gabriel Prestes Perini`
- **Aluno 1 - Cartão UFRGS**: `00334582`

- **Aluno 2 - Nome**: `Bruno Machado Haberkamp`
- **Aluno 2 - Cartão UFRGS**: `00314594`

## Descrição da aplicação.

- **Título do trabalho**: `Rail Rush`
-  Jogo 3D de corrida infinita, feito em C++11 com OpenGL 3.3, que soma pontos pela distância e coleta de moedas, com obstáculos e power-ups. O personagem principal corre automaticamente e o jogador pode trocar entre 3 faixas, rolar e pular para evitar obstáculos e coletar moedas. O personagem pode coletar power-ups para incrementar seus ganhos no jogo. A velocidade aumenta com o tempo e é game over quando ele colide com um obstáculo.
-  A funcionalidade extra que implementamos foi a de particulas, que são exibidas depois do jogador coletar uma moeda ou power-up. 30 na coleta de moedas e 80 na coleta dos power-ups (na cor do tipo do power-up). elas disparam para cima, caem sob o efeito da gravidade, quicam no chão, encolhem e desaparecem aos poucos.
-  ## Como rodar o jogo (todos os comandos)

Todos os comandos rodam na raiz do repositório, salvo os que começam com `cd bin/...`. O executável só funciona de dentro de `bin/<plataforma>/`: ele carrega modelos, texturas e shaders por caminhos relativos (`../../data`, `../../src`), e de outra pasta dá erro "Cannot open image file".

### macOS

```bash
brew install glfw cmake          # uma vez (cmake só para os testes de lógica)
make -f Makefile.macOS           # compila para bin/macOS/main
make -f Makefile.macOS run       # compila e roda
make -f Makefile.macOS clean     # apaga o compilado
cd bin/macOS && ./main           # roda sem recompilar
```

### Linux (Ubuntu)

```bash
sudo apt-get install build-essential cmake make libx11-dev libxrandr-dev \
                     libxinerama-dev libxcursor-dev libgl-dev     # uma vez
sudo apt-get install libgl1-mesa-dev libxxf86vm-dev               # só se for Linux Mint

cmake --workflow --preset configure-build-run   # configura, compila e roda
cmake -B build -S .                             # só configura
cmake --build build                             # só compila (bin/Linux/main)
cmake --build build -- run                      # roda
cmake --build build -- clean                    # apaga o compilado
make                                            # atalho: chama os presets do CMake
make run                                        # atalho: compila e roda
cd bin/Linux && ./main                          # roda sem recompilar

cmake -B build -S . -DCMAKE_BUILD_TYPE=Release  # build Release (mais rápido)
cmake --build build
```

### Windows (MinGW UCRT, no Git Bash ou PowerShell)

```bash
winget install BrechtSanders.WinLibs.POSIX.UCRT   # uma vez: g++, cmake e ninja (abrir terminal novo depois)

# Debug (padrão) -> bin/Debug/
cmake -G Ninja -B build -S .
cmake --build build

# Release (use este na apresentação) -> bin/Release/
cmake -G Ninja -B build-release -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build-release

cd bin/Release && ./main.exe     # Git Bash (ou cd bin/Debug && ./main.exe)
```

```powershell
cd bin\Release; .\main.exe       # PowerShell (ou cd bin\Debug; .\main.exe)
```
- Ambos os integrantes estiveram presentes na idealização e especificação da aplicação. Gabriel gerou os commits iniciais junto ao Claude, mas tudo sempre verificado por ambos integrantes. Bruno cuidou mais da parte do personagem e suas animações dentro do jogo.
- 
