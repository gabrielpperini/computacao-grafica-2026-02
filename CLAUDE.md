# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Contexto

Trabalho final de **INF01047 — Computação Gráfica e Visualização I (INF/UFRGS)**, feito em dupla.
O projeto é o jogo *Rail Rush* (corredor infinito sobre trilhos, `SPEC.md`), uma aplicação OpenGL 3.3
core profile em C++11 (GLFW + GLAD + GLM + Dear ImGui), que carrega modelos `.obj` via tinyobjloader
e texturas via stb_image. Estado em 2026-11-01 (fim da Tarefa 7.2 e da onda de correção da revisão
final, `docs/prompts/final-fixlist.md`): jogo completo e polido; falta só a entrega humana (Tarefa 7.3:
`README.md`, vídeo, metadados). Em 2026-12-07 o branch `animacao-esqueletica` trocou o personagem de partes
rígidas por dois personagens com **animação esquelética** (veja "Assets" e `docs/PLANO-IMPLEMENTACAO.md`,
Tarefa 7.4); **esse branch foi verificado só no macOS** (veja "Builds e testes verificados").

O enunciado completo está em `ordem-trabalho.md` (versão 2026-09-16). **Em caso de conflito entre
este arquivo e `ordem-trabalho.md`, o enunciado prevalece** — várias regras abaixo são
eliminatórias (nota zero) ou geram desconto direto de nota.

---

## ⚠️ Regras obrigatórias (violação = nota zero ou desconto)

### 1. Commits de código gerado por IA

Todo commit cujo código foi gerado ou editado por IA **deve ter a mensagem iniciada por `IA: `**.

```
IA: implementa curva de Bézier cúbica para movimentação do inimigo
```

Commits escritos à mão pela dupla **não** levam esse prefixo. Não misture código humano e código
de IA no mesmo commit — a separação no histórico do Git é obrigatória.

### 2. Registro dos prompts

O prompt que gerou o código precisa estar no repositório. Convenção deste repo: registrar em
**`PROMPTS.md`**, commitado junto com o código gerado; o texto exato entregue a cada subagente
(briefs, listas de correção, decisões do coordenador, achados das revisões) fica em
**`docs/prompts/`** (veja a entrada "Execução do plano por subagentes" do `PROMPTS.md`; ao despachar
trabalho novo por subagente, copie o brief para lá). A alternativa permitida pelo enunciado é
colocar o prompt na própria mensagem do commit, precedido de `PROMPT:` em maiúsculo — nesse caso
use uma das duas formas de forma consistente, nunca metade em cada.

### 3. Arquivos que a IA NÃO pode escrever

- **`SPEC.md`** — proibido pelo enunciado ("não pode utilizar ferramentas de IA para escrever
  esta especificação"). Leia para entender o escopo; nunca edite.
- **`README.md`** (relatório final) — "O uso de IA para escrever o relatório é proibido".

Se for pedido para preencher esses arquivos, recuse e explique o motivo. Ajudar a **revisar** ou
apontar inconsistências é aceitável; escrever o conteúdo não é.

### 4. Código copiado de terceiros

Todo trecho de código de fonte externa deve ter comentário com a palavra **`FONTE`** em maiúsculo,
identificando de onde veio, e a licença precisa permitir o uso:

```cpp
// FONTE: https://github.com/opengl-tutorials/ogl — Ray-OBB intersection (licença WTFPL)
```

Assets (modelos 3D, texturas, fontes, áudio) só podem entrar no repositório público se a licença
permitir redistribuição. As fontes dos assets vão em **`data/FONTES.txt`** (já existe, com os
links do Polyhaven). Arquivo externo que não possa ir para o GitHub deve ser documentado no
`README.md` com instruções explícitas de como obtê-lo.

### 5. APIs e bibliotecas permitidas

Somente **APIs gráficas de baixo nível**: OpenGL, Direct3D, Metal, WebGPU, Vulkan. Motores
gráficos são proibidos (Unity, Unreal, Godot, raylib, pygame, Ogre, Three.js, Bevy, …).
Bibliotecas utilitárias não-gráficas são permitidas; o enunciado sugere explicitamente
`imgui` (GUI), `freetype-gl` (texto) e `miniaudio` (áudio).

### 6. Funções de matriz proibidas

A dupla precisa implementar Model, View e Projection por conta própria. **Nunca** use:

```
gluLookAt()  gluOrtho2D()  gluPerspective()  gluPickMatrix()  gluProject()  gluUnProject()
glm::lookAt()  glm::ortho()  glm::perspective()  glm::pickMatrix()
glm::rotate()  glm::scale()  glm::translate()
```

Use sempre os helpers de `include/matrices.h`: `Matrix_Translate`, `Matrix_Scale`,
`Matrix_Rotate_X/Y/Z`, `Matrix_Rotate`, `Matrix_Camera_View`, `Matrix_Perspective`,
`Matrix_Orthographic`, `crossproduct`, `dotproduct`, `norm`. GLM só para os *tipos*
(`glm::vec4`, `glm::mat4`) e para `glm::value_ptr`.

### 7. Testes de colisão em arquivo separado

Os testes de intersecção **devem** ficar em **`src/collisions.cpp`** (nome exigido pelo
enunciado, é critério de avaliação). Ele existe desde a Tarefa 2.1 e já está nos dois builds; todo
teste de intersecção novo vai para ele (veja "Ao adicionar um novo arquivo `.cpp`" se criar outro).

### 8. Histórico do Git

- Avanço **incremental**: um commit único com 100% do código final é inaceitável.
- **Ambos os integrantes** da dupla precisam ter commits no histórico (nota individual depende
  disso). Não crie commits em nome do outro integrante — em pair programming, alternem quem
  commita.
- Sempre `git push` antes de coletar o hash do commit final para a entrega.

---

## Prazos

| Data | O quê |
|---|---|
| 21/09/2026 | Google Forms + primeira versão completa do `SPEC.md` (depois da revisão do professor, `SPEC.md` fica congelado) |
| 04 e 11/11/2026 | Avaliação parcial em laboratório (precisa compilar e rodar) |
| 07 e 09/12/2026 | Apresentação final para a turma (máx. 10 min) |
| 11/12/2026, 23h55 | Entrega final no Moodle |

---

## Plano de implementação

O plano do jogo *Rail Rush* (o que está em `SPEC.md`) está em
**[`docs/PLANO-IMPLEMENTACAO.md`](docs/PLANO-IMPLEMENTACAO.md)**, dividido em 8 fases (0 a 7) com
prazos alinhados às avaliações parciais. Antes de implementar qualquer coisa, leia a fase/tarefa
correspondente: ele fixa a arquitetura (lógica sem OpenGL em módulos testáveis, coordenadas de
pista `(lateral, altura, s)`), nomes de arquivos, assinaturas e constantes. Ao concluir uma tarefa,
marque os checkboxes no plano e atualize o checklist abaixo no mesmo commit. Se a implementação
precisar divergir do plano, atualize o plano junto.

---

## Requisitos técnicos e estado atual do código base

Checklist de avaliação. **Todos os requisitos estão atendidos (✅)**; a coluna "Estado" diz onde cada um
mora no código e como é verificado.

| Requisito | Estado |
|---|---|
| Matrizes Model/View/Projection próprias | ✅ `include/matrices.h` |
| Malhas poligonais complexas | ✅ Tarefa 3.2 + animação esquelética (2026-12-07): dois personagens com esqueleto de 23 juntas e pesos de pele, **Protagonist_B ("guri") e Protagonist_A ("guria")** do KayKit Mystery Monthly Series 5 (CC0, `data/kaykit/protagonists/*.glb`, ~7.8k e ~8.7k triângulos; assets de terceiros, não malha autoral), trem de metrô (3 carros do Kenney Train Kit, ~2–2.5k triângulos cada), 6 prédios (Kenney City Kit, 2.2–3.6k), poste curvo, e malhas procedurais (`tools/gen_models.py`): barreiras, placa, moeda com aro, ímã, tênis, ficha x2, cofrinho, porco voador (até ~3.9k), túnel (módulo de abóbada e portal com moldura), rampa (estrutura metálica + tábuas) e prédios de tijolo de 2–4 andares com janelas recuadas (revisão final) |
| Interação por mouse **e** teclado | ✅ teclado: controles do jogador em `HandleKey()`; mouse: na câmera livre (Tarefa 5.1, `C`) o cursor é capturado e o movimento gira o olhar (`CursorPosCallback`). Fora da câmera livre o mouse clica nos botões da GUI do menu, da pausa e do game over (Tarefa 6.2, ImGui) |
| Transformações geométricas controladas pelo usuário | ✅ o jogador (troca de faixa, pulo, rolamento) é transformado pela matriz de pista a partir do teclado; e o corpo é **animado por esqueleto**: a hierarquia de 23 juntas (pai antes do filho) tem uma pose local T/R/S por junta (clipes da KayKit lidos em tempo de execução e misturados por nós: `Slerp`, `BlendPoses`), as matrizes globais são `global[i] = global[pai]·local[i]` e as de pele `global[i]·inverse_bind[i]` (`skeleton.cpp`, quatérnio → matriz e T·R·S próprios, sem `glm::rotate`/`scale`/`translate`), aplicadas aos vértices pelos pesos na GPU (*skinning* no vertex shader). Corrida, pulo, desvio na troca de faixa e queda do game over vêm dos clipes; o rolamento é procedural (encolhe o corpo, gira 360° em torno do eixo lateral e estica de volta, `RotateJointInModelSpace`) — veja "Assets" |
| Duas câmeras consideravelmente distintas | ✅ (1) 3ª pessoa look-at (`ThirdPersonCamera`, `camera.cpp`), com a adaptação ao túnel do SPEC (Tarefa 4.2: dentro do túnel desce para 2.2 m e chega a 4 m do jogador, suavemente, e volta ao sair; nunca encosta no teto de 7 m); (2) câmera livre "fly" (`FreeCamera`, Tarefa 5.1): `C` alterna `PLAYING` ↔ `FREE_CAMERA` com o jogo congelado, WASD/Espaço/Shift voam a 10 m/s, o mouse gira (pitch ±89°) |
| Instâncias (≥2 Model matrices sobre o mesmo VAO) | ✅ cada modelo é carregado uma vez e desenhado com uma `model` por ocorrência: moedas, barreiras, placas, carros de trem, prédios (6 modelos da Kenney + 3 de tijolo em ~28 posições), postes, módulos de túnel (um a cada 4 m) e portais |
| Testes de intersecção com propósito, em `collisions.cpp` | ✅ `Game::Update()`: caixa varrida do jogador × partes dos obstáculos (`AABBIntersectsAABB`, com a varredura em `SweepAABB`/`SweepAABBAlongZ`, também em `collisions.cpp`) → game over; esfera da moeda × caixa do jogador (`SphereIntersectsAABB`) → coleta; Tarefa 4.4: rampa sob a pegada (`RampHeightUnder`/`RampHeightAt`) → o jogador sobe nela; pouso no teto do trem (`LandsOnTop`, com a base interpolada no instante em que entra na pegada do trem) → anda em cima dele (o trem só mata abaixo do teto); teto do túnel (`CeilingPenetration`, `TunnelApproachCeiling`) → a cabeça não atravessa a abóbada; Tarefa 5.2: power-up × caixa do jogador (`SphereIntersectsAABB`) → coleta, e esfera de alcance do ímã × moeda (`SphereIntersectsSphere`) → a moeda é puxada; revisão final: em pé sobre o teto (`StandsOnTop`) → o trem não mata e vira o chão da câmera, trem móvel × obstáculo à frente na faixa (`StopBehindAlongZ`) → para, e sobreposição ao longo de s no spawn (`SpanTouchesBoxAlongZ`, `PointNearBoxAlongZ`); câmera livre: esfera da câmera × chão, caixas do cenário/obstáculos/jogador e peças do túnel (`FreeCameraBlocked`, `SphereHitsTunnel`) → ela não atravessa nada e desliza ao longo do que encosta — `game.cpp` e `main.cpp` só chamam |
| Iluminação **não-trivial** em todos os objetos | ✅ Blinn-Phong (ambiente + difuso + especular) com sol direcional + até 8 luzes pontuais (lâmpadas dos postes e do teto dos túneis, atenuação quadrática, com fade suave ao entrar/sair das 8 mais próximas — revisão final); dentro dos túneis o sol e o céu não chegam (`SkyVisibility()` no shader) e, com a câmera lá dentro, o ambiente dos pontos dentro do túnel cai para 60% numa rampa de 0.5 s (o que fica fora, visto pela boca, mantém a luz do dia); **Phong** (por fragmento) em todos os objetos e **Gouraud** (por vértice, `shading_mode = 1`) nas moedas; material por tipo de objeto em `MaterialFor()` (`main.cpp`); **sombras do sol** por shadow mapping (passe de profundidade com `Matrix_Orthographic`/`Matrix_Camera_View`, PCF de 12 amostras) e **luz indireta** aproximada (hemisfério céu/chão, preenchimento do céu, oclusão perto do chão e na sombra) — veja "Sombras e luz indireta" |
| Texturas em todos os objetos, ≥3 imagens distintas | ✅ `DrawObject()` liga uma textura por objeto na unidade 0; 12 imagens (`g_Tex`): terreno, brita, madeira dos dormentes, metal dos trilhos, tijolos (portais e prédios de tijolo), pedra dos muros (`stone_wall`) e da abóbada dos túneis (`castle_wall_slates`) (Poly Haven), colormaps da Kenney (trem, prédios, poste), a textura dos personagens da KayKit (`protagonist_texture.png`, UV do glTF) e o atlas procedural (barreiras, placa, moeda, power-ups, vidraças); padrões em densidade fixa por metro (nada esticado). SPEC "paredes com texturas de pedra, prédios com texturas de tijolos": muros de pedra contínuos ao lado da pista e 1 em cada 3 prédios de tijolo (revisão final, veja "Muros de pedra e prédios de tijolo") |
| Curva de Bézier cúbica movimentando ≥1 objeto | ✅ `include/bezier.h`, `src/bezier.cpp`; porco voador do cofrinho (`Game::pig`, Tarefa 5.3) |
| Túneis (SPEC) | ✅ Tarefa 4.2: o gerador às vezes (1/3 de chance por reta elegível) põe um túnel de 40–80 m (múltiplo de 4 m) entre duas retas (reta, túnel, reta; nunca na largada); módulos de abóbada de pedra (vão de 10 m, 7 m de altura: trens passam em todas as faixas) e portais de tijolo como instâncias, luminárias no teto a cada 10 m como luzes pontuais; prédios e postes de rua são omitidos ao longo do túnel |
| Pista com trechos curvos (SPEC) | ✅ Tarefa 4.1: o gerador de `track.cpp` alterna reta (60–150 m; a da largada ≥ 100 m) e curva (raio 40 m, 45°–90°, para os dois lados); jogador, câmera, obstáculos, moedas, chão/trilhos/dormentes, prédios e postes seguem `FrameAt(s)`; trens (e rampas) só em retas — no spawn, o que cairia numa curva vira placa |
| Animações baseadas em Δt | ✅ `ComputeFrameDt()` em `main.cpp` e `Game::Update()` usam `ClampFrameDt()` (`game.cpp`: NaN/negativo/zero → 0, o resto limitado a `MAX_DT`); animações acumulam `dt`; trens em movimento: `velocity * dt` (Tarefa 4.3) |
| Rampas para subir nos trens (SPEC) | ✅ Tarefa 4.4: metade dos trens parados ganha uma rampa (8 m, 0 → 3.2 m) colada à frente; o jogador sobe correndo, anda no teto, pula de um teto para outro ou troca de faixa para o teto vizinho, e cai no fim do trem ou ao trocar para uma faixa vazia; a câmera sobe junto com o chão (não com o pulo) (veja "Rampas e tetos") |
| Trens em movimento (SPEC: velocidade dos trens) | ✅ Tarefa 4.3: ~22% dos trens nascem móveis (`MOVING_TRAIN_CHANCE` = 1/3 sorteado, mas só os que cumprem o aviso e a faixa livre; 478 de 2138 em `logic_tests`) (`MOVING_TRAIN_SPEED` = 8 m/s na direção do jogador), com ≥ 3 s de aviso e sem quebrar a garantia de faixa livre; para ao chegar ao começo da reta onde nasceu ou a 0.5 m de outro obstáculo da faixa; colisão varre também a caixa do obstáculo (veja "Trens móveis") |
| Objetivo e lógica de controle não-triviais | ✅ corrida infinita com obstáculos gerados por chunks (sempre há faixa livre), pular/rolar/desviar, moedas, pontuação, power-ups clássicos (ímã, tênis, multiplicador x2: 10 s cada, renovam sem empilhar; veja "Power-ups"), cofrinho com porco voador (5.3; o 1º power-up de cada corrida é sempre um cofrinho, a partir de 150 m) e, na Tarefa 6.2, menu, pausa e fim de jogo com reinício (cada corrida nova tem semente nova; veja "GUI") |
| Funcionalidade extra obrigatória | ✅ (1) Tarefa 6.1: sistema de partículas na coleta (`include/particles.h`, `src/particles.cpp`, sem GL): `Game::events` registra cada moeda/power-up coletado (posição de pista); `main.cpp` converte para o mundo e chama `ParticleSystem::Emit` (30 douradas na moeda, 80 na cor do tipo no power-up); pool fixo de 512 (sem alocação em jogo; cheio = as novas substituem as de menor vida restante, Tarefa 7.1b), vida 0.4–0.9 s, gravidade 6 m/s², quicam no chão da pista (`floor_y` do `Emit`; o sprite nunca o atravessa), movimento com `dt` (congela fora de PLAYING); desenho como billboards (matriz de modelo montada à mão com os eixos da câmera), sprite redondo procedural no fragment shader (`object_id == PARTICLE`, uniform `particle_alpha`), blending aditivo com `glDepthMask(GL_FALSE)` depois dos opacos. (2) Tarefa 6.2: GUI com Dear ImGui v1.92.9b (`third_party/imgui/`, MIT): menu, pausa, game over e HUD (veja "GUI") |

Bugs que custam nota na avaliação: Z-fighting, texturas esticadas, colisões incorretas,
movimentação travada ou com flickering, e qualquer crash durante a demonstração.

**Qualidade visual e desempenho (Tarefa 7.1, partes a e b, concluída):** névoa por distância (90–145 m
da câmera, cor do céu) esconde o fim do cenário gerado; um chão "até o horizonte" (quadrado centrado
na câmera, 5 cm abaixo das faixas, mesma textura em coordenadas de mundo) cobre o que fica além das
faixas de terreno; UV do chão e dos trilhos sem esticar nas curvas; o vão dos portais fica na sombra
do túnel (sem anel claro); as nervuras do teto do trem são achatadas (o pé não entra nelas);
partículas quicam no chão; a GUI cabe em janelas baixas. Varredura de Z-fighting com o E2E
`visual_audit` (13 poses rasantes da câmera livre, 18 desde a revisão final: nada encontrado além do que foi corrigido).
Desempenho (E2E `perf_heavy`, túnel + trens + 512 partículas + porco, sem vsync, GTX 1070; medido de
novo depois da revisão final, com muros e prédios de tijolo): Release ~580–650 fps, Debug ~140–145 fps
(~7 ms por quadro). A posição da câmera vai para os shaders como uniform (`camera_position`), em vez
de `inverse(view)` por fragmento (revisão final: ganho só aparece em GPU fraca; na GTX 1070 o
quadro é limitado pela CPU). **Conferir no laboratório** — o
build padrão do CMake é Debug (limitado pela CPU: geração das faixas a cada quadro); para a
apresentação, prefira o Release. Limitações conhecidas: objetos do cenário (prédios, postes, túneis)
só existem em ≈ −20…+150 m do jogador (na câmera livre, voando para longe, só sobra o chão);
o vão entre os dormentes de faixas vizinhas aparece como uma linha de brita contínua quando a câmera
fica alinhada com ele (geometria, não é Z-fighting).

**Builds e testes verificados (Tarefa 7.2):** Windows (MinGW UCRT, Debug e Release, `-G Ninja`, build limpo
sem warnings do nosso código) e Linux (Ubuntu 24.04 em Docker: `make`, `cmake --build`, `logic_tests`; o
binário `main` linka com `lib-linux/libglfw3.a`). **macOS** (2026-11-04, Apple Silicon, macOS 26, clang do
Xcode CLT, `brew install glfw cmake`): `make -f Makefile.macOS` compila sem warnings do nosso código,
`logic_tests` OK (alvo CMake, que só funciona para ele no macOS: o `main` do CMake linka com a GLFW do Linux)
e o E2E completo com `E2E_BIN_DIR=bin/macOS` (34/34; `perf_heavy` ~110 fps no build `-g` do Makefile). Dois
bugs corrigidos nesse teste: o `-L` da GLFW do Homebrew no ARM é `/opt/homebrew/lib` (não `Cellar`), e o
viewport inicial vem de `glfwGetFramebufferSize` (no Retina o framebuffer de 800x600 tem 1600x1200; antes a
cena ocupava só 1/4 da janela). MSVC (`lib-vc2022/`) não foi testado.
Apt/winget/CMake exigidos estão em `COMPILACAO.md`.

**Branch `animacao-esqueletica` (2026-12-07, só macOS):** `make -f Makefile.macOS` compila sem warnings do nosso
código (só os preexistentes de `dejavufont.h` e `glad.c`), `logic_tests` OK (alvo CMake) e o E2E completo com
`E2E_BIN_DIR=bin/macOS` passou **43/43** (`perf_heavy` 11.08 ms médio, 90 fps, no build `-g`, Apple Silicon;
limite de 16 ms; antes da animação esquelética ~10.1–10.2 ms no mesmo Mac). **Windows (MinGW, Debug e Release) e
Linux não foram testados com este branch:** a dupla precisa rodar de novo `logic_tests` e `bash tests/run_e2e.sh`
antes de juntar na `main`.

**Resto do laboratório anterior, sem efeito:** `src/buildtriangles.cpp` não é compilado por
nenhum build. (As variáveis `g_AngleX/Y/Z`, `g_ForearmAngle*` e `g_TorsoPosition*` e as teclas
`X`/`Y`/`Z` foram removidas na Tarefa 0.1.)

---

## Build e execução

Os módulos de lógica sem GL têm testes com `assert` em `tests/logic_tests.cpp` (alvo CMake `logic_tests`):
`cmake --build build --target logic_tests` e depois `./bin/Linux/logic_tests` (no Windows,
`bin/Debug/logic_tests.exe`); imprime `OK` se tudo passar. Não entra no `Makefile.macOS`. A parte gráfica
não tem teste automatizado: a verificação é compilar e inspecionar visualmente a aplicação rodando.

**macOS** (requer `brew install glfw`):

```bash
make -f Makefile.macOS       # compila para bin/macOS/main
make -f Makefile.macOS run   # compila e executa
make -f Makefile.macOS clean
```

**Linux / CMake** (opção preferida no Linux):

```bash
cmake --workflow --preset configure-build-run   # configura + compila + executa
cmake -B build -S . && cmake --build build      # só compila (bin/Linux/main)
cmake --build build -- run
cmake --build build -- clean
make                                            # atalho: chama os presets do CMake
make run
```

**Windows**: só via CMake/VSCode com MinGW ou MSVC — o `CMakeLists.txt` detecta a toolchain e
escolhe o `libglfw3.a`/`glfw3.lib` correto dentro de `lib-mingw-32/`, `lib-mingw-64/`,
`lib-ucrt-64/` ou `lib-vc2022/`. Detalhes de setup em `COMPILACAO.md` (caminho testado: WinLibs MinGW UCRT
via `winget`, que traz g++, CMake e Ninja). Build Release separado (medição e apresentação):
`cmake -G Ninja -B build-release -S . -DCMAKE_BUILD_TYPE=Release && cmake --build build-release` →
`bin/Release/` (`build-release/` está no `.gitignore`). `bash tests/run_e2e.sh` usa `bin/Debug`; para o
Release, `E2E_BIN_DIR=bin/Release bash tests/run_e2e.sh`.

O `README.md` da entrega final precisa explicar todos os passos de compilação e execução, e o
critério "facilidade de compilação e execução, com instruções corretas e reproduzíveis" é
avaliado — mantenha `COMPILACAO.md` e os builds coerentes com a realidade.

### O executável só funciona a partir de `bin/<plataforma>/`

`main.cpp` carrega assets por caminhos relativos fixos: `../../data/*.obj`, `../../data/*.jpg` e
`../../src/shader_*.glsl`. Por isso todos os alvos `run` fazem `cd bin/<plataforma> && ./main`.
Rodar o binário de outro diretório falha com "Cannot open image file" ou erro ao carregar shader.

### Tecla `R` recarrega os shaders em runtime

Editar `src/shader_vertex.glsl` ou `src/shader_fragment.glsl` **não exige recompilar**: basta
apertar `R` com a janela em foco (`LoadShadersFromFiles()` é chamada de novo).

### Testes E2E (`--autotest`)

`src/autotest.cpp` roda o executável real com dt fixo (1/60 s), teclas injetadas, screenshots
PNG e checagem de `glGetError`. Depois de compilar, na raiz do repo: `bash tests/run_e2e.sh`
(todos os cenários, ou `bash tests/run_e2e.sh smoke`); sai com código ≠ 0 se algum falhar.
Manualmente: `cd bin/<plataforma> && ./main --autotest <cenario>` (`--autotest-list` lista os
nomes). Screenshots em `bin/<plataforma>/e2e/<cenario>_<rotulo>.png`: abra com a ferramenta
Read para conferir visualmente. **Para criar um cenário** edite só `BuildScenarios()` em
`src/autotest.cpp` (o roteiro está documentado no topo do arquivo). Toda tarefa que muda
comportamento visível deve acrescentar um cenário. As teclas do harness passam por
`HandleKey()` (em `main.cpp`), nunca por `Correcao_KeyCallback()`. O `final_check` lê o estado
do jogo pelo global `g_Game` (semente fixa 12345 no autotest). Um cenário falha também com
passos além da duração ou se a janela fechar antes do fim. Opcionais por cenário: `setup`
(configura `g_Game` antes do 1º quadro — `SetupNoSpawn` desliga o spawn de obstáculos para
cenários que não podem terminar em colisão), `frame_hook` (registra estados intermediários) e
`start_in_menu` (o jogo começa no MENU; sem ela o autotest pula o menu e começa em PLAYING).
Botões da GUI são clicados pelo rótulo: `AutotestStep{t, 0, 0, NULL, 0, 0, "Jogar"}` agenda um
clique real na fila de eventos do ImGui (aperta no quadro seguinte, solta no outro: a ação
acontece 2 quadros depois; botão fora da tela = falha).
Cenários atuais: `smoke`, `lane_jump_roll` (faixa, pulo, rolamento; sem spawn), `long_run`
(60 s de corrida; sem spawn), `obstacle_types` (close-up de cada obstáculo e das moedas),
`coins` (fileira de boas-vindas coletada), `lighting` (Blinn-Phong com spawn), `showcase`
(arranjo fixo com um exemplar de cada obstáculo, 2 trens e moedas, + foto do pulo — imagem para
o README/vídeo), `overpass` (câmera livre vendo de cima e do eixo da pista a rodovia sobre o 1º túnel), `sky_sun` (câmera livre olhando para o sol e para o alto: gradiente, sol e nuvens), `shadows` (mesmo arranjo; confere que o shadow map foi criado e fotografa as sombras
correndo e no pulo), `powerups` (ímã + x2 + tênis + cofrinho postos na faixa do jogador, moedas só nas faixas vizinhas:
confere que o ímã as coleta, que valem 20 pontos com o x2 e 10 depois que expira, e que o pulo
com tênis é > 1.8x o comum; fotos com o HUD de tempos), `game_over` (bate sem entrada) e `restart` /
`restart_space` (Enter/Espaço reiniciam; Espaço não vira pulo), `curve` (jogador posto 24 m
antes da 1ª curva, troca de faixa dentro dela; fotos de entrada, meio e saída),
`curve_obstacles` (barreiras, placa e moedas dentro da curva e trem na reta seguinte),
`moving_train` / `moving_train_hit` (trem móvel posto na faixa do jogador: ele desvia e o trem passa
ao lado / não desvia e bate no instante previsto pela cinemática), `tunnel`
(atravessa o 1º túnel com um trem parado na faixa -1 e troca de faixa lá dentro; confere altura
da câmera antes/dentro/depois, transições sem salto, folga até o teto e o escurecimento) e
`tunnel_side` (portal visto de longe, saindo da curva anterior), `tunnel_train_camera` (jogador na faixa 1 e dois trens parados na faixa 0 dentro do túnel:
confere em todo quadro que a câmera nunca entra no trem nem fica a menos de 0.35 m dele), e os da GUI (Tarefa 6.2):
`menu_pause` (menu → "Controles" → "Voltar" → "Controles" → `Esc` → "Jogar"; P pausa/continua; ESC pausa sem fechar a janela e
"Continuar" volta; confere que o relógio do jogo só anda em PLAYING), `pause_freeze` (pausa no
meio do voo do porco com partículas e ímã ativos: nada se mexe), `gui_buttons` ("Reiniciar",
"Menu", "Jogar"), `game_over_gui` (janela de fim de jogo; Enter recomeça) e `game_over_menu`
(botão "Menu" do fim de jogo e "Jogar"); da Tarefa 7.1a, `gui_keys` (setas/WASD no MENU e no PAUSED não mexem
no jogador, Enter inicia sem pular, P e ESC saem da câmera livre direto para a pausa) e `marathon`
(600 s de jogo com spawn ligado e um piloto automático que segue a faixa segura e pula/rola as barreiras:
60 s de quadros × 10 passos de lógica por quadro, feitos no `frame_hook`; confere 0 mortes, sem erro de GL
e que obstáculos, moedas, power-ups, partículas e segmentos da pista ficam em contagens limitadas; leva ~30 s,
dentro do timeout de 60 s do `run_e2e.sh`); da Tarefa 7.1b, `gui_small_window` (o hook redimensiona a
janela para 640x400 com a tela "Controles" — "Voltar" inteiro, sem "Jogar"/"Sair" — e para 480x270 no menu: "Jogar" clicável),
`character_select` (animação esquelética: menu → botão "Personagem: Guri" vira a guria → "Jogar" → P → "Menu" → "Personagem: Guria" volta ao guri → "Jogar"; o hook sujou antes o estado de animação — pulo no ar, inclinação do desvio, fase da passada, relógio da queda — e confere que cada troca o zera; fotos do menu com a vitrine do personagem e da corrida de cada um), `death_animation` (o hook põe um trem à frente e pula ~0.15 s antes de bater: morre no ar; fotos da queda com a janela de fim de jogo no alto; confere a morte no ar e o relógio da queda), `lane_dodge` (congela as trocas de faixa em 4 momentos — começo do desvio, desvio completo, voltando à corrida e desvio completo para o outro lado — e fotografa de frente; confere a inclinação em cada foto), `jump_animation` (congela o pulo em 6 momentos — decolagem, subida, topo sobre uma barreira baixa posta pelo hook, descida, perto do chão e amortecimento — e fotografa de lado; confere as fases do voo crescendo, o pouso e que o jogador não morre), `run_animation` (congela a corrida em 4 momentos do ciclo e fotografa de lado; confere que todas as fotos são com o jogador no chão e que ele andou entre elas), `roll_animation` (congela a cambalhota em 5 momentos com a câmera livre e fotografa de lado; na 3ª foto, de frente, ela passa sob uma barreira alta posta pelo hook; confere que as fotos caem dentro do rolamento, com a fase avançando, e que o jogador não morre), `player_model` (câmera livre de frente, 3/4, lado e costas — de cima e na altura da cabeça — do personagem; uma foto por pose), `visual_audit` (câmera livre posta pelo hook com `g_FreeCamera.StartAt()` em 18 poses rasantes —
trilhos, borda do leito, rampa, barreira, teto do trem, portal, chão e parede do túnel, prédios e
terreno numa curva, portal de saída e, da revisão final, topo e ponta do muro de pedra, fachada de
tijolo, vão muro/prédio e abóbada de pedra —, levando `g_Game.player.s` junto; uma foto por pose para inspeção)
e `perf_heavy` (túnel + trens + moedas + ímã + porco + 80 partículas por quadro; imprime
`E2E perf_heavy: ... media ... fps, 1% mais lento ...` com o tempo de relógio por quadro; desde a Tarefa 7.2
**falha se a média passar de 16 ms** — `PERF_MAX_AVG_MS`, vale também no Debug, onde mede ~7 ms na GTX 1070; com
OpenGL por software — `GL_RENDERER` llvmpipe/softpipe/"Software"/"Microsoft Basic Render" — só avisa, revisão final)
e, da revisão final, `focus_pause` (perder o foco/minimizar pausa: o hook chama `HandleWindowFocusLost()`, o
mesmo tratamento dos callbacks de foco e minimização, que ignoram os eventos reais no autotest) e
`free_camera_collision` (a câmera livre, posta pelo hook em 3 poses, voa contra a frente de um trem, desce até o
chão e voa de lado contra um prédio; confere que para encostada, a menos de um sub-passo, sem entrar).
No `--autotest` a janela abre **sem pegar o foco** e o teclado e o mouse reais são ignorados (`KeyCallback()`, depois do `Correcao_KeyCallback`, e `CursorPosCallback()` retornam com `Autotest_Active()`): dá para usar o computador durante a bateria sem mudar o resultado (antes, teclas digitadas em outra janela caíam no cenário e derrubavam `game_over`, `roof_hop` e `ramp_side_block`). No `--demo` a entrada real vale normalmente.
`run_e2e.sh` roda tudo em ~10 min no Windows (o `marathon` sozinho leva ~30 s) e, se o comando `timeout` não existir
(macOS padrão), roda os cenários sem limite de tempo (usa `gtimeout` se houver).
**Não fixe valores de s ligados
à semente**: os cenários de curva/túnel acham o segmento com `FindFirstSegment()` (no `setup`, ou
numa cópia de `g_Game.track` em `BuildScenarios()` quando os tempos dependem do comprimento).

### Demonstração ao vivo (`--demo`, apresentação final)

`./main --demo <cenario>` (a partir de `bin/<plataforma>/`; `--demo-list` lista os `demo_*`) roda o MESMO
roteiro de um cenário de `BuildScenarios()` (setup, frame_hook, teclas, cliques) em **tempo real** (dt do
relógio, vsync), sem screenshots, com a janela **maximizada** e **sem fechá-la no fim**: o jogo fica como o
roteiro deixou e o teclado/mouse voltam para quem apresenta. Opcional por cenário: `end_pause` (no fim do
roteiro, PLAYING → PAUSED; vale também no `--autotest`). No `--demo`, `Autotest_Active()` é **false** (o jogo age
como o normal: cursor capturado na câmera livre, semente nova em "Jogar de novo", pausa ao perder o foco depois
do roteiro); `Autotest_DemoMode()` e `Autotest_ScriptRunning()` (roteiro não terminado, nos dois modos) existem
para o resto. A semente inicial continua fixa (12345: o ensaio é igual à apresentação). Erro de GL na demo só
gera aviso; o `final_check` roda no fim e imprime `DEMO <nome>: roteiro terminou, estado esperado OK` (ensaio).
Cenários (em `AddDemoScenarios()`, **na ordem do deck**): `demo_menu` (menu, quem apresenta clica), `demo_curve_tunnel`
(troca de faixa na curva antes do 1º túnel, atravessa o túnel; pausa), `demo_free_camera` (entra na câmera livre e
sobe; fica nela), `demo_ramp_roof` (rampa, teto, pulo de teto, rolamento e pulo de barreiras; pausa),
`demo_powerups_pig` (ímã, x2 e cofrinho; pausa no fim do voo) e `demo_death` (bate num trem no ar; fim de jogo).
Spawn **ligado** (depois do roteiro o jogo segue normal): `DemoPrepare()` gera os chunks até um `s` e apaga o que
trouxeram, e o hook apaga trens móveis que nascem durante o roteiro; as entradas do piloto disparam pela posição
do jogador (`DemoInput`), não pelo relógio. No E2E (`run_e2e.sh`) cada `demo_*` roda como cenário normal e o
`final_check` confere o estado esperado (as fotos `e2e/demo_*.png` são o plano B do deck). `bash tests/run_demo.sh`
roda todas na ordem (fechar a janela abre a próxima; `run_demo.sh 4` recomeça da 4ª; `--list`); executável:
`bin/Release` no Windows (cai para `bin/Debug`), `bin/macOS`, `bin/Linux`, ou `DEMO_BIN_DIR`. Roteiros de fala em
`docs/apresentacao/` (a análise crítica do uso de IA é da dupla).

### Ao adicionar um novo arquivo `.cpp`

É preciso registrá-lo em **dois** lugares independentes (três se for módulo sem GL):

1. a lista `SOURCES` no topo de `CMakeLists.txt` (o CMake aborta com `FATAL_ERROR` se um arquivo
   listado não existir);
2. a linha do `g++` em `Makefile.macOS` (ela lista os fontes explicitamente);
3. se for lógica sem GL testada em `tests/logic_tests.cpp`, o alvo `logic_tests` do `CMakeLists.txt`
   (hoje também com `skeleton.cpp`, `cgltf.cpp`, `gltf_character.cpp` e `player_pose.cpp`).

Includes novos entram nos dois builds (`third_party/cgltf` já está no `main` e no `logic_tests` do CMake e
no `-I` do `Makefile.macOS`). `include/matrices.h` define funções não-`inline` no header: **só `main.cpp` pode
incluí-lo**; os módulos de animação montam as matrizes com funções próprias (`skeleton.cpp`).

`Makefile.macOS` já lista `src/correcao.cpp` (onde `Correcao_KeyCallback()` está definida).
Os fontes do Dear ImGui (`third_party/imgui/`) ficam numa lista separada, `IMGUI_SOURCES`, só do
executável `main` (não do `logic_tests`); no `Makefile.macOS` estão na mesma linha do `g++`, com
`-I ./third_party/imgui -I ./third_party/imgui/backends`.

---

## Arquitetura

**Mapa dos módulos** (sem GL = testado por `tests/logic_tests.cpp`, que é o alvo CMake `logic_tests`):

| Arquivo | Papel | GL? |
|---|---|---|
| `include/game_config.h` | constantes de gameplay | não |
| `src/collisions.cpp` | todos os testes de intersecção (AABB, esfera, rampa, pouso, varredura, túnel, câmera livre) | não |
| `src/bezier.cpp` | Bézier cúbica e tangente (porco do cofrinho) | não |
| `src/track.cpp` | segmentos reta/curva/túnel, `FrameAt(s)`, faixas de malha do chão | não |
| `src/game.cpp` | estados, jogador, spawn, pontuação, power-ups, porco | não |
| `src/camera.cpp` | câmera em 3ª pessoa e câmera livre | não |
| `src/scenery.cpp` | prédios (Kenney e de tijolo), postes, luzes (escolha + fade), túneis visíveis, faixas de chão/trilhos/muros de pedra | não |
| `src/particles.cpp` | pool de partículas (extra obrigatório) | não |
| `src/skeleton.cpp` | matemática do esqueleto: `Slerp`, quatérnio → matriz, T·R·S, `SampleClip`, `BlendPoses`/`BlendJoints`, matrizes globais e de pele, `RotateJointInModelSpace` (tudo implementado por nós; GLM só como tipo) | não |
| `src/cgltf.cpp`, `third_party/cgltf/cgltf.h` | *wrapper* da biblioteca header-only cgltf v1.15 (MIT, leitor de glTF/GLB) | não |
| `src/gltf_character.cpp` | `LoadSkinnedCharacter` (malha com pesos de pele + esqueleto, pai antes do filho) e `LoadClips` (clipes por nome ligados às juntas por nome; a translação da raiz é descartada) | não |
| `src/player_pose.cpp` | pose do jogador por esqueleto: escolhe e mistura os clipes da KayKit (corrida, pulo, pouso, desvio, morte), monta a cambalhota procedural e acha o `lift` que mantém os pés no chão; `PLAYER_DRAW_HEIGHT`, `PlayerDrawCenterZ`, `PlayerModelScale` | não |
| `src/animation.cpp` | estado das animações do jogador: `JumpAnim` (fase do voo e pouso) e `LaneAnim` (inclinação da troca de faixa) | não |
| `src/main.cpp` | janela, shaders, texturas, VAOs, desenho, callbacks, GUI (ImGui) | sim |
| `src/autotest.cpp` | harness E2E (`--autotest`) | sim |
| `src/shader_vertex.glsl`, `src/shader_fragment.glsl` | Blinn-Phong (Phong e Gouraud), UV, névoa | sim |

**Como testar:** `logic_tests` (rápido, sem janela) e `bash tests/run_e2e.sh` (cenários com janela real e
GPU); detalhes em "Build e execução" e em `COMPILACAO.md`.

`src/main.cpp` (~3000 linhas) cuida de janela, shaders, texturas, VAOs, desenho, callbacks e GUI. A
lógica sem OpenGL fica em módulos testados por `tests/logic_tests.cpp`: `track.cpp` (pista e
referencial `FrameAt(s)`), `game.cpp` (estado, jogador, regras, spawn de obstáculos/moedas por
chunks, colisões, pontuação; global `g_Game` em `main.cpp`), `collisions.cpp` (todos os testes
de intersecção), `bezier.cpp` (Bézier cúbica), `particles.cpp` (pool de partículas), `animation.cpp` (fase do pulo e inclinação do desvio), `skeleton.cpp`/`gltf_character.cpp`/`player_pose.cpp` (animação esquelética),
`camera.cpp` (`ThirdPersonCamera`: pose look-at suavizada no referencial da pista) e
`scenery.cpp` (faixas de chão/dormentes/trilhos, prédios, postes e peças/lâmpadas dos túneis do
trecho visível `[s-20, s+150]`, sem prédios/postes junto aos túneis; as faixas começam na grade de 1 m em s para o chão facetado das curvas não
"deslizar" entre quadros). Os demais
`.cpp` são bibliotecas de apoio: `textrendering.cpp` (texto de depuração da tecla H via `include/dejavufont.h`),
`tiny_obj_loader.cpp`, `stb_image.cpp`, `cgltf.cpp` e `glad.c` são apenas *wrappers* de header-only libs,
`autotest.cpp` é o harness E2E e `correcao.cpp` é infraestrutura de correção automatizada.

**Faixas dinâmicas:** chão, dormentes e trilhos não são OBJ: `DynamicStripMesh` (em `main.cpp`)
cria VAO e VBOs uma vez com capacidade máxima (`GL_DYNAMIC_DRAW`), e a cada quadro `scenery.cpp`
gera os vértices em coordenadas de mundo e `UpdateDynamicStripMesh()` os reenvia com
`glBufferSubData`; o desenho é `GL_TRIANGLE_STRIP` com `model` = identidade, todas as faixas num
único `glMultiDrawArrays` (os dormentes são ~3.4k faixas de 4 vértices, uma por face). O chão tem
2 texturas: a faixa 0 (leito, brita) e as faixas 1–2 (terreno) são desenhadas separadas
(`first_strip`/`strip_count`). Trilhos = topo + 2 laterais (`AppendWallStrip`) sobre os dormentes
(`RAIL_HEIGHT` 0.18 m, `SLEEPER_HEIGHT` 0.06 m). UV sem esticar nas curvas (Tarefa 7.1b,
`StripUvMode` em `track.h`): o chão usa `STRIP_UV_WORLD_XZ` (UV = mundo/tile, mesma densidade em
todo x) e os trilhos `STRIP_UV_ALONG_TRACK` (v = comprimento de arco do próprio trilho,
`s + x·heading`); as UV têm a origem num múltiplo do ladrilho (pequenas, sem perder precisão).

### Pipeline de carga de geometria

```
LoadObjToScene("../../data/x.obj", merge_as = NULL)
  → ObjModel(...)                       // tinyobjloader; lança se algum shape estiver sem nome
  → ComputeNormals(&model)              // gera normais por vértice se o OBJ não trouxer
  → BuildTrianglesAndAddToVirtualScene  // cria VAO + VBOs + índices, calcula a AABB
  → g_VirtualScene["<nome do shape>"]   // std::map<std::string, SceneObject>
  → DrawObject("<nome do shape>", ...)  // textura + uniforms + DrawVirtualObject (glDrawElements)
```

A chave de `g_VirtualScene` é o **nome do objeto dentro do arquivo OBJ** (`coin`,
`barrier_low`, `the_cube`...), não o nome do arquivo — **exceto** com `merge_as`: todos os
shapes do arquivo viram um único objeto com esse nome (usado nos modelos da Kenney, que repetem o
nome do grupo e usam nomes genéricos como `wheels-front` em vários arquivos: `train_front`,
`building_a`, `lamp_post`...). Use `FindSceneObject()`/`ObjectSize()`, que
abortam com mensagem se o nome não existir (nunca `g_VirtualScene[nome]`, que insere um objeto
vazio em silêncio). Um OBJ com vários shapes vira várias entradas
compartilhando o mesmo VAO. Objetos sem nome no OBJ fazem o programa lançar exceção.

Para **instâncias** (requisito obrigatório), basta chamar `DrawObject()` (ou `DrawVirtualObject()`)
várias vezes com `model` diferente entre as chamadas — o VAO é reaproveitado, nenhum vértice é duplicado.
A AABB em `SceneObject.bbox_min/bbox_max` está em coordenadas de modelo e é a base natural para
os testes de colisão.

**Personagem com esqueleto** (animação esquelética, 2026-12-07; não passa por `g_VirtualScene` nem por OBJ):

```
LoadSkinnedCharacter("../../data/kaykit/protagonists/Protagonist_B.glb")   // cgltf: malha + pesos + esqueleto
LoadPlayerClips("../../data", skeleton, &clips)                            // 7 clipes dos .glb de character-animations/
  → LoadPlayerCharacter()   // main.cpp: VAO próprio (GL_STATIC_DRAW) em g_Characters[2]
  → ComputePlayerFrame()    // UMA vez por quadro, antes do passe de sombra: ComputePlayerPose → GlobalMatrices
                            //   → SkinMatrices → g_PlayerSkin (+ g_PlayerModel, a matriz de modelo do jogador)
  → DrawPlayer()            // envia bone_matrices e skinned = 1, glDrawElements, volta skinned = 0
```

`g_Characters[0]` = Protagonist_B ("guri", padrão, `PLAYER_CHARACTER_GURI`), `g_Characters[1]` = Protagonist_A
("guria"); cada um tem a sua malha, o seu esqueleto (mesmos nomes, ordem própria de juntas) e os seus clipes
ligados a ele. O esqueleto tem 23 juntas (`MAX_BONES` = 32). `DrawPlayer()` roda nos dois passes (cor e sombra
do sol) com a mesma pose, então a sombra do jogador é animada.

### Contrato C++ ↔ GLSL

Três pontos precisam ser mantidos em sincronia manualmente:

- **Atributos de vértice**: `location 0` = posição (`vec4`), `1` = normal (`vec4`), `2` = texcoords
  (`vec2`). Definidos em `BuildTrianglesAndAddToVirtualScene()` e declarados em
  `shader_vertex.glsl`. Os VBOs de normal e textura só são criados se o OBJ tiver esses dados. Só o
  VAO do personagem (`LoadPlayerCharacter()`) tem também `location 3` = `bone_ids` (`uvec4`, inteiros:
  `glVertexAttribIPointer` com `GL_UNSIGNED_BYTE`) e `4` = `bone_weights` (`vec4`); os demais VAOs não os
  ligam e o shader só os lê com `skinned != 0`.
- **Uniforms**: `model`, `view`, `projection`, `camera_position` (posição da câmera no mundo, nos dois
  shaders; revisão final), `object_id`, `uv_mode`, `uv_scale`, `bbox_min`, `bbox_max` e os de
  iluminação (`sun_direction`, `sun_color`, `ambient_color`, `num_point_lights`, `point_light_position[8]`,
  `point_light_color[8]`, `shading_mode`, `material_kd_tint`, `material_ks`, `material_q`, `material_emissive`,
  e dos túneis: `num_tunnels`, `tunnel_start[4]`, `tunnel_forward[4]`, `tunnel_shape`; da névoa:
  `fog_color`, `fog_params`; do céu: `sun_disc_direction`, `sun_disc_params`, `sky_zenith_color`; das sombras e da luz indireta: `ambient_ground_color`, `sky_fill_color`,
  `shadow_matrix`, `shadow_params`, `shadow_pass`, sampler `shadow_map` na unidade 1; do *skinning*:
  `skinned` (0/1) e `bone_matrices[MAX_BONES]`) têm seus
  locations cacheados nos globais `g_*_uniform` em `LoadShadersFromFiles()`. Um uniform novo
  precisa ser declarado no shader, ter o global criado e o `glGetUniformLocation()` adicionado ali.
- **Tamanhos dos arrays**: `MAX_POINT_LIGHTS` (`scenery.h`), `MAX_TUNNELS` (= `MAX_SHADER_TUNNELS`,
  `main.cpp`) e `MAX_BONES` (`main.cpp`, 32: `bone_matrices[MAX_BONES]`; o carregamento aborta se o esqueleto
  passar disso) **não** são definidos nos shaders: `LoadShader()` insere os `#define` logo depois do
  `#version` (com `#line 2`, para os números de linha dos erros baterem com o arquivo). Uma fonte só.
- **IDs de objeto e modos de UV**: as constantes `const int` (`PLAYER`, `GROUND`, ..., `LAMP_POLE`, `SLEEPER`,
  `WALL` (muros de pedra e paredes dos prédios de tijolo), `SUN` (quad do céu) e
  `UV_OBJ`/`UV_PLANAR_XZ`/`UV_BBOX_XY`/`UV_SPHERICAL`/`UV_BOX`) vivem em `include/object_ids.h` e são
  **copiadas** para o topo de `shader_fragment.glsl` (a sintaxe é a mesma em C++ e GLSL) — alterar
  um exige alterar o outro. Não são `#define` porque `BARRIER_LOW`, `SIGN`, `TRAIN` etc. também
  são nomes de `ObstacleType` (`game.h`). O fragment
  shader usa `uv_mode` para gerar U,V (UV do OBJ, planar XZ em coordenadas de mundo, planar XY
  normalizado pela AABB, ou esférico) e multiplica por `uv_scale`. O "visual" de cada tipo de objeto
  (tom sobre a textura, Ks, q, emissivo, Phong/Gouraud) **não** é ramificado por `object_id` no
  shader: `MaterialFor(object_id)` em `main.cpp` devolve o `Material` e `ApplyMaterial()` o envia
  como uniforms a cada desenho (`DrawObject()`/`DrawDynamicStripMesh()`).

**Iluminação** (Tarefa 3.1): Blinn-Phong `Kd*(ambiente + Σ I·max(0,n·l)) + Ks*Σ I·max(0,n·h)^q`
(`h = normalize(l+v)`), com o sol (`sun_direction` aponta da superfície PARA o sol) e as
`MAX_POINT_LIGHTS` (8) lâmpadas de poste mais próximas do jogador (`ComputeLamps()` +
`PickPointLights()` em `scenery.cpp`; atenuação `1/(1 + 0.09d + 0.032d²)`). **Fade das luzes** (revisão
final): cada luz escolhida tem um peso (`PointLightWeight`, smoothstep) que multiplica a cor: 1 longe
do corte e 0 na distância da 1ª luz que ficou de fora (no máximo `POINT_LIGHT_MAX_DIST` = 60 m,
`POINT_LIGHT_FADE_WIDTH` = 8 m), então a 8ª e a 9ª têm peso 0 na troca. As candidatas vão até
`LIGHT_CANDIDATE_BEHIND` = 60 m atrás do jogador (só se desenha o que está a ≤ 20 m atrás), e a
distância efetiva ganha `LightEdgePenalty()` nos últimos 25 m: uma luz sai da lista já com peso 0.
Por isso a pista é mantida `DESPAWN_BEHIND + TRACK_KEEP_MARGIN` = 65 m para trás (`game_config.h`).
Teste: `Test_PointLightsNoPop` (maior salto de intensidade por passo de 5 cm: 0.04; sem o fade, 1). A função `BlinnPhong()`
está **duplicada** em `shader_vertex.glsl` (Gouraud: `gouraud_diffuse`/`gouraud_specular` por vértice)
e `shader_fragment.glsl` (Phong): GLSL não tem include, então os dois blocos devem ficar textualmente
idênticos. As cabeças dos postes (`LAMP`) são emissivas.

**Sombras e luz indireta** (2026-12-07, pedido da dupla): **shadow mapping** do sol. `CreateShadowMap()`
(`main.cpp`) cria uma textura de profundidade `SHADOW_MAP_SIZE` = 4096² (limitada a `GL_MAX_TEXTURE_SIZE`;
framebuffer incompleto = jogo sem sombras, `g_ShadowMapSize = 0`) com comparação no hardware
(`sampler2DShadow`), ligada **sempre na unidade 1**. A cada quadro, `ComputeSunShadowMatrices()` monta a view
do sol (`Matrix_Camera_View` na origem olhando para `-SUN_DIRECTION`) e uma `Matrix_Orthographic` de lado
2·`SHADOW_RADIUS` (110 m) centrada `SHADOW_CENTER_AHEAD` (35 m) à frente da câmera, com o centro arredondado
para a grade de texels (sem tremular). O laço principal monta as listas/faixas uma vez e desenha os
"projetores" (lambda `draw_shadow_casters`: tudo menos o chão e as luminárias do túnel; as peças do túnel à
parte) primeiro no FBO do mapa (`shadow_pass = 1`: o vertex shader não faz Gouraud e o fragment shader só
retorna; sem culling, com `glPolygonOffset`; o mapa sai da unidade 1 durante o passe) e depois no passe
normal. No bloco duplicado dos shaders, `SunShadow(p, n)` desloca o ponto pela normal (mais em ângulo
rasante), aplica `SHADOW_DEPTH_BIAS` e faz PCF com 12 amostras de Poisson; some suavemente na borda do mapa
(além de ~90 m da câmera não há sombra). Dentro do túnel (`SkyVisibility` = 0) o mapa nem é consultado.
**Luz indireta** em `BlinnPhong`: ambiente em hemisfério (`ambient_color` = céu em cima,
`ambient_ground_color` = sol rebatido pelo chão embaixo, misturados por `n.y`), `sky_fill_color` só difusa
vinda do lado oposto ao sol, oclusão de contato (faces não horizontais escurecem até 45% nos 1.2 m de baixo)
e o ambiente cai para 45% na sombra do sol. Com as sombras, os postes ficaram mais fracos
(`LAMP_LIGHT_COLOR` = (1.0, 0.72, 0.36); com 2.8 eles "lavavam" as sombras de dia) e o sol mais baixo e de
lado (`SUN_DIRECTION` = (0.6, 0.9, 0.6)), com sombras mais compridas. Custo: ~1.5 ms por quadro no
`perf_heavy` (Mac M-series, build `-g`). E2E: `shadows`.

**Túneis** (Tarefa 4.2): `Track` gera segmentos retos com `tunnel = true` (veja `track.h`);
`TunnelOverlaps()` tira prédios e postes de rua de perto deles. As medidas da seção (`TUNNEL_*` em
`scenery.h`) são as mesmas de `tools/gen_models.py` (`tunnel_section.obj`, `tunnel_portal.obj`):
alterar nos dois. O túnel não tem piso (o chão é o leito: sem Z-fighting). O shader recebe os
túneis visíveis (`ComputeVisibleTunnels()`) e `SkyVisibility(p)` (no bloco duplicado de
`BlinnPhong`) corta o sol e reduz o ambiente para `tunnel_shape.w` dentro do volume — a
"sombra" do túnel, visível também de fora. As luminárias do teto (`ComputeTunnelLamps()`, bloco
emissivo `LAMP`) entram na mesma escolha das 8 luzes mais próximas que os postes. Com a CÂMERA
(em `s - g_Camera.Back()`) no túnel, `g_TunnelDimming` (rampa linear de `StepTunnelDimming()`)
multiplica por até `TUNNEL_AMBIENT_FACTOR` (0.6) a fração do ambiente que sobra **dentro** do túnel (`tunnel_shape.w`); o sol e o ambiente globais não mudam (bug corrigido em 2026-12-07: antes eles caíam para 20%/60% na cena toda e os prédios vistos pela boca do túnel ficavam escuros). O volume enviado ao shader vai da
face de fora de um portal à do outro (`TUNNEL_SHADOW_PORTAL_EXTENSION` = profundidade do portal − 5 cm,
Tarefa 7.1b): o vão dos portais fica na sombra e a fachada fica fora dela, sem piscar.

**Fundo da cidade e rodovia sobre os túneis** (2026-12-07, pedido da dupla: sem "descampado"): além da fileira
da frente (`ComputeBuildings`, x = ±9), `AppendBackdropBuildings()` (`scenery.cpp`) acrescenta `BACK_ROW_COUNT` = 2
fileiras de cada lado (x = ±17.5 e ±27 m, escala 1.3 e 1.65, defasadas meia posição; no lado de dentro das curvas
fica 1 em 2 ou nenhuma, para não se cruzarem) e uma fileira de 7 prédios atravessada na pista em
`START_BACKDROP_S` = −22 m, com a fachada para +s (`BuildingInstance.faces_forward`): é o fundo da vitrine do menu.
`ComputeBuildings` continua só com a fileira da frente (os `logic_tests` dependem disso); `main.cpp` junta as duas
listas para desenhar, projetar sombra e na colisão da câmera livre (`BuildingCollisionBox` usa `scale` e gira a
caixa com `faces_forward`). **Viadutos**: no meio de cada túnel (`ComputeOverpasses`) uma rodovia atravessa a pista
acima do portal (tabuleiro de 9.5 a 10.5 m, muretas até 11.4 m) e continua como ponte sobre pilares até
`OVERPASS_REACH` (96 m) de cada lado: `data/procedural/overpass.obj` (`model_overpass` em `tools/gen_models.py`;
objetos `overpass_road`, `_lines`, `_concrete` e `_pier`; medidas `OVERPASS_*` em `scenery.h`, iguais às `OVP_*` do
script — alterar nos dois), desenhado por `DrawOverpass()` com módulos de 12 m como instâncias. Os prédios das
fileiras de trás que cruzariam o tabuleiro são omitidos; tabuleiro e colunas entram em
`AppendSceneryCollisionBoxes` (`FREE_CAMERA_TRACK_REACH` passou a 33.5 m, para cobrir a fileira mais afastada).
E2E: `overpass` (câmera livre de cima e do eixo da pista). Custo: `perf_heavy` ~12 ms no build `-g` do Mac.

**Céu, sol e nuvens** (2026-12-07, pedido da dupla): `DrawSky()` (`main.cpp`) desenha, antes dos opacos e sem
z-buffer, um quad perpendicular à visão a `SKY_DRAW_DISTANCE` (200 m) que cobre o quadro (`object_id == SUN`). O
fragment shader pinta cada pixel pela direção vista da câmera com `SkyColor()`: gradiente de `fog_color`
(`SKY_COLOR`, horizonte) até `sky_zenith_color`, halo do sol (`SunGlow`) e nuvens procedurais (fbm de ruído de
valor no plano `dir.xz/dir.y`, somem perto do horizonte); o quad soma o disco do sol. O sol desenhado
(`SunDiscDirection()`) tem o azimute de `SUN_DIRECTION` (sombras coerentes), mas `SUN_DISC_ELEVATION` ≈ 13° (a luz
vem de 47°, fora do quadro da câmera de perseguição). A névoa também usa `SkyColor()`: objeto enevoado some no céu
que está atrás dele. Uniforms: `sun_disc_direction`, `sun_disc_params`, `sky_zenith_color`. E2E: `sky_sun`.

**Névoa e chão até o horizonte** (Tarefa 7.1b): o fragment shader mistura a cor final (depois da
correção gamma) com `fog_color` = `SKY_COLOR` (a mesma do `glClearColor`) por
`smoothstep(FOG_START = 90, FOG_END = 145, distância à câmera)`; com a câmera no túnel
(`fog_params.z` = `g_TunnelDimming`) os pontos também dentro dele ficam sem névoa. Partículas e GUI não
passam por ela. `DrawGroundPlane()` desenha, por último entre os opacos, um quadrado horizontal de lado
`2·FOG_END + 40` centrado na câmera, `GROUND_PLANE_DROP` (5 cm) abaixo das faixas, com a textura de
terreno em `UV_PLANAR_XZ` (`uv_scale = 1/GROUND_TEXTURE_TILE`, o mesmo ladrilho das faixas de terreno).

**Muros de pedra e prédios de tijolo** (revisão final, item 3; SPEC "paredes com texturas de pedra,
prédios com texturas de tijolos"; `images/spec/image3.png`): muros de contenção dos dois lados
(`BuildRetainingWallStrips()`/`RetainingWallRanges()` em `scenery.cpp`, desenhados como a malha dinâmica
`g_RetainingWalls`, id `WALL`, textura `stone_wall` em metros / 2.5): centro em x = ±`RETAINING_WALL_X`
(5.85 m), 0.24 m × 1.6 m, entre a haste dos postes (até 5.68 m) e a face dos prédios (6 m), seguindo a
pista também nas curvas (sem frestas), fora dos túneis e a 2.5 m dos portais, com tampa nas pontas
cortadas. Nada do jogo encosta neles (as faixas vão até 3.6 m). Prédios: 1 em cada `BRICK_BUILDING_EVERY`
(3) posições de cada lado (fases diferentes nos dois lados) é de tijolo (`BuildingInstance.brick_floors`
2–4, `DrawBrickBuilding()`): `data/procedural/brick_building.obj` (`tools/gen_models.py`,
`model_brick_building`), planta 6 × 6 m em escala 1, objetos `brick_building_N_walls` (red_brick, UV em
metros / 2, 2 janelas recuadas por andar em cada face), `_windows` (vidro, atlas) e `_trim` (embasamento,
peitoris e cornija/telhado, atlas). A abóbada do túnel usa `castle_wall_slates` (`VAULT_UV_SCALE`); o
portal continua de tijolo. E2E: `visual_audit` tem poses do topo e da ponta do muro, da fachada de
tijolo, do vão muro/prédio e da abóbada.

**Obstáculos e moedas**: `Game` gera um chunk de `CHUNK_LENGTH` por vez (até `s + SPAWN_AHEAD`)
e descarta o que fica `DESPAWN_BEHIND` para trás. Cada obstáculo é uma `AABB` em coordenadas
de pista; `ObstacleParts()` devolve as caixas sólidas (a barreira alta tem viga + 2 postes) e é
usada **tanto na colisão quanto no desenho**. As medidas vêm de **uma única tabela**,
`OBSTACLE_SIZE` em `game.h` (extensões padrão do `Game`); `DrawObstacle()` escala o modelo do tipo
para a união das partes, então a AABB do modelo desenhado **coincide** com a caixa de colisão (os
modelos procedurais já são feitos nessas medidas; o trem são 3 carros em fila, escala
≈ 2.0 × 2.2 × 1.7, com o **teto plano** dos carros — `TRAIN_MODEL_ROOF_Y` — no topo da caixa, onde o jogador anda; as
nervuras do teto, que passavam 0.2 m da caixa, são achatadas ao carregar o OBJ (`LoadObjToScene(..., max_y)`,
Tarefa 7.1b) e viram uma placa de ~1 cm). Mudou uma medida? Mude só `OBSTACLE_SIZE` (e, se for um modelo procedural,
`tools/gen_models.py`). A colisão usa a caixa varrida do jogador (antes ∪ depois do passo, `SweepAABB`) e a do obstáculo que andou (`SweepAABBAlongZ`) contra
tunneling. A caixa do jogador (`PLAYER_HALF_WIDTH` 0.42 × `PLAYER_HALF_DEPTH` 0.45, altura `PLAYER_HEIGHT` 1.8 m) vem da
animação esquelética: os Protagonists são desenhados com `PLAYER_DRAW_HEIGHT` = 1.26 m (menores que a caixa de
colisão) e as meias-medidas são as do tronco, da cabeça com o boné e da mochila do guri correndo e desviando
(`Test_PlayerFitsCollisionBox`: |x| 0.413 m, z ±0.449 m), arredondadas para cima em 1 cm. A caixa ficou mais
funda que a antiga (0.27 → 0.45): **a morte de frente acontece mais cedo** que antes. Braços e pernas balançando
ficam de fora dela (veja "Limitações conhecidas"). As cabines do trem têm escala lateral própria
(`DrawObstacle`) para os retrovisores não saírem da caixa de 2.2 m. O passo que vira `GAME_OVER` encerra o
`Update` antes de coletar e pontuar. `spawn_enabled = false` desliga a geração (testes de física).

**Trens móveis (Tarefa 4.3)**: `Obstacle.velocity < 0` (`-MOVING_TRAIN_SPEED`) anda o trem
`velocity * dt` por quadro (`Game::MoveObstacles`, antes das colisões; só `velocity < 0` anda); a
caixa e `s` andam juntos. O trem para de vez (`velocity = 0`) quando a ponta dianteira
(`box.min.z`) passaria de `Obstacle.min_s` (começo da sequência de retas/túneis onde nasceu,
`Track::StraightRunStart`, guardado no spawn) ou entraria na folga `TRAIN_STOP_GAP` de outro
obstáculo da mesma faixa à frente. A colisão varre também o obstáculo (caixa antes ∪ depois do
passo): a velocidade de fechamento chega a 38 m/s. **Spawn** (`GenerateChunk` + `CanSpawnMoving`):
só trens (já garantidos em reta) e só se `MovingRandom01() < MOVING_TRAIN_CHANCE` — gerador próprio
`moving_rng_`, então a sequência de tipos/posições dos obstáculos NÃO muda — com
`s - player.s >= (speed + 8) * MOVING_TRAIN_WARNING` e a faixa do trem **não segura em nenhum chunk**
de `[ponta mais baixa que ele alcança antes do jogador − 16 m, s + metade do comprimento]`
(`SafeLaneOfChunk`): assim quem segue a faixa segura de cada chunk nunca cruza com ele, mesmo que
ele entre em chunks anteriores. Se alguma condição falha, o trem nasce parado. Garantias testadas
em `logic_tests` (`Test_MovingTrainsSpawnAndStayPassable`: piloto que segue a faixa segura em 30
sementes × 5 km nunca bate em placa/trem).

**Rampas e tetos (Tarefa 4.4)**: `RAMP` (mesma largura/altura do trem em `OBSTACLE_SIZE`) fica
sempre colada à frente (lado de s menor) de um `TRAIN` **parado** da mesma faixa
(`Game::MakeRampFor`). Spawn: cada trem parado sorteia `RampRandom01() < RAMP_CHANCE` (gerador
próprio `ramp_rng_`, sorteio sempre feito: o resto do spawn não muda — `ramps_enabled = false` só
para o teste que confere isso) e só ganha rampa se ela cabe no chunk do trem (entra na emenda livre
do começo dele; ela nunca mata, então a troca de faixa ali continua possível), fora de túnel e sem
túnel até `RAMP_TUNNEL_CLEARANCE` (20 m) depois do fim do trem — quem está no teto nunca entra num
túnel. Física (`Game::MoveVertically`): o "chão" é o apoio mais alto sob a pegada do jogador entre
leito (0), rampas (`RampHeightUnder`: altura na frente da pegada, então os pés chegam a 3.2 m
exatamente na emenda com o trem) e tetos em que ele pousou (`LandsOnTop`, tolerância
`ROOF_TOLERANCE`; no ar só com `vy <= 0`). Em pé, segue o apoio (sobe a rampa); sem apoio (fim do
trem, faixa vazia), cai. A rampa nunca mata, e a **lateral dela é parede**
(`Game::BlockRampSides` + `RampSideBlocks`): uma troca de faixa que entraria de lado na rampa
acima de `RAMP_STEP_HEIGHT` (0.4 m) dos pés é desfeita (para encostado por fora, faixa alvo volta
para a de onde veio, altura igual); no começo baixo da rampa entra e sobe. No
teste de morte o trem em cujo teto ele está (ou em pé na altura do teto, sobre ele) é ignorado e os demais trens só matam abaixo de
`teto - ROOF_TOLERANCE` (senão a caixa varrida de quem sai pela lateral do teto encostaria nele).
No túnel a cabeça é limitada pela abóbada (`TunnelCeilingHeight` + `CeilingPenetration`).
`Game::GroundHeight()` (apoio sob os pés, ignorando o arco do pulo) ergue a câmera
(`ThirdPersonCamera::Update(..., ground_y)`, suavizada). Modelo: `data/procedural/ramp.obj` com
`ramp_frame` (metal_plate) e `ramp_deck` (tábuas, rough_wood), desenhados com a AABB de
`ramp_frame`; o topo das tábuas é a mesma reta de `RampHeightAt`. E2E: `ramp_train`, `roof_hop`,
`ramp_side_block`.

**Power-ups (Tarefa 5.2)**: `PowerUp { PowerUpType type; int lane; float s; bool collected; }`
(`MAGNET`, `SNEAKERS`, `MULTIPLIER`, `PIGGY`) em `Game::powerups`; esfera de coleta
`POWERUP_RADIUS` a `POWERUP_HEIGHT` na faixa, testada contra a caixa varrida do jogador
(`SphereIntersectsAABB`). Spawn (`Game::GeneratePowerUp`): 1 chance em 6 por chunk
(`POWERUP_CHUNK_CHANCE`) — exceto o **primeiro power-up de cada corrida, que é sempre um cofrinho**
(revisão final, item 8: nenhum power-up antes de `FIRST_PIGGY_MIN_S` = 150 m; dali em diante cada chunk
tenta pôr o cofrinho, sem depender do sorteio, onde a regra do túnel deixa; em 43 de 60 sementes ele
fica até 300 m, no pior caso em 387 m; `Test_FirstPowerUpIsPiggy`) —, sempre na faixa segura do chunk, no primeiro de 16 pontos do chunk que
fique a `POWERUP_CLEARANCE` de qualquer obstáculo/moeda da faixa; gerador próprio `powerup_rng_`
(3 sorteios por chunk, sempre consumidos: o resto do spawn não muda; `powerups_enabled = false`
só para o teste que confere isso). `Game::powerup_timer[tipo]` conta segundos só em `PLAYING` (pausa,
câmera livre e game over congelam); pegar de novo o mesmo tipo volta a `POWERUP_DURATION` (não
empilha). **Ímã**: com ele ativo, moedas a `MAGNET_RADIUS` do centro do jogador (`SphereIntersectsSphere`)
viram `Coin::pulled` e voam (posição livre `px/py/ps`, `CoinCenter()`) a `speed + MAGNET_PULL_SPEED`
m/s até ele, e continuam mesmo se o ímã acabar. **Tênis**: `HandleInput(JUMP)` usa
`JUMP_VELOCITY * SNEAKERS_JUMP_MULT` (apogeu ~4.5 m; passa por cima de placas); a câmera acompanha
pulos acima de `CAMERA_JUMP_FREE_HEIGHT` (`Game::CameraTargetHeight()`). **Multiplicador**:
`multiplier = 2` enquanto ativo (moeda = 10·multiplier). **Cofrinho**: sem duração; só incrementa
`Game::piggy_pickups`, que o `Update` consome no mesmo passo para lançar o porco (Tarefa 5.3, abaixo). **Túnel**: o teto da abóbada
limita a caixa do jogador inteira (frente ou traseira dentro) e, nos `TUNNEL_APPROACH_LENGTH` m
antes da boca, vale com folga `TUNNEL_APPROACH_SLOPE` por metro de distância
(`TunnelApproachCeiling`, `Track::TunnelDistanceAhead`): um pulo alto que entra no túnel no ar
é achatado aos poucos, sem tranco (`Test_SneakersTunnelEntryNoPop`). Desenho: `DrawPowerUp()`
(modelo flutuando e girando, `g_PowerUpSpin/Bob` acumulam `dt`; material com leve emissivo por
tipo). HUD (`Gui_Hud()`, ImGui): uma linha "Ímã/Tênis/Pontos x2 [barra] N s" por efeito ativo.

**Cofrinho e porco voador (Tarefa 5.3)**: `include/bezier.h`/`src/bezier.cpp` (sem GL) têm
`CubicBezier()` (forma de Bernstein, implementação própria) e `CubicBezierTangent()` (derivada).
`Game::pig` (`FlyingPig { active, t, coin_timer, p[4] }`) voa pelos pontos de controle
`PIGGY_CONTROL` em coordenadas de pista **relativas ao jogador** (o `z` soma `player.s` a cada
quadro: `PigTrackPosition()`); `t += dt / PIGGY_FLIGHT_TIME` (só em `PLAYING`: pausa e câmera livre
congelam). `piggy_pickups` é consumido em `StepFlyingPig`: só lança com nenhum porco ativo, e os
pedidos recebidos com ele voando são descartados (nunca dois porcos). A cada `PIGGY_COIN_INTERVAL`
de voo solta uma `Coin` (≈26 por voo) no `s` absoluto do porco, na faixa mais próxima do `x` dele
(limitada a -1..1); a moeda nasce na altura do porco (`Coin::falling`, `vy`) e cai com `GRAVITY * dt`
até `COIN_HEIGHT` (o `x` visual vai do ponto de saída ao centro da faixa em `CoinCenter()`); depois é
moeda normal (coletável, o ímã a puxa). Se o ponto de pouso encosta em qualquer parte de obstáculo
(trem, rampa, barreira, placa), a moeda é **pulada** (`DropPigCoin`; teto de trem não recebe moeda).
`PigTrackVelocity()` (derivada/`PIGGY_FLIGHT_TIME` + `player.speed` em z) orienta o desenho:
`DrawFlyingPig()` (`main.cpp`) usa guinada `atan2(-vx, vz)` e arfagem pela componente vertical no
referencial da pista no `s` do porco; o modelo `flying_pig` tem a cabeça em +Z (daí o meia-volta) e
as asas (objetos `flying_pig_wing_*`) batem em torno da raiz com fase em função de `t`. O cofrinho **não nasce** com túnel nos `PIGGY_SPAWN_TUNNEL_CLEARANCE` (160 m) à frente (viraria
outro tipo, mesmo sorteio) e `DropPigCoin` pula moedas soltas dentro de túnel: o porco voa acima da
abóbada. Pontos de controle (relativos ao jogador): `(-5,5,12)`, `(3,8,20)`, `(-3,8,28)`,
`(5,5,36)`, dentro do quadro da câmera de perseguição. E2E: `piggy`.

**Texturas**: os objetos usam **uma** unidade de textura (0, sampler `TextureImage0`); a unidade 1 é do
shadow map do sol (veja "Sombras e luz indireta"). `LoadTextureImage()`
devolve o id da textura (`GL_REPEAT` em S e T, parâmetros guardados na própria textura, sem sampler
object) e não depende mais da ordem das chamadas; os ids ficam em `g_Tex` (`main.cpp`). Quem desenha usa
`DrawObject(nome, model, object_id, textura, uv_mode, uv_scale, tint)`, que liga a textura na unidade 0,
envia os uniforms (o `tint` multiplica o Kd do material: tons dos prédios) e chama
`DrawVirtualObject()`. Para textura repetida (chão, paredes) use
`uv_scale > 1` ou `UV_PLANAR_XZ`. Para caixas escaladas de forma não uniforme (prédios) use
`UV_BOX`: projeção por face em metros do objeto (escala lida das colunas de `model`), com
`uv_scale` = repetições por metro — os tijolos não esticam.

**Assets (Tarefa 3.2)** — fontes e licenças em `data/FONTES.txt`, todos CC0:
- `data/kenney/<kit>/`: OBJ + MTL + `Textures/*.png` + `License.txt` da Kenney, **sem modificação**
  (UV para uma "colormap"; desenhar com `UV_OBJ`). Para trocar/adicionar um modelo da Kenney,
  copie OBJ+MTL+textura do pacote e carregue com `merge_as`.
- `data/procedural/`: gerados por `tools/gen_models.py` (só stdlib; `python tools/gen_models.py`
  na raiz regera tudo, inclusive `atlas.png`). **Não edite os OBJ à mão**: edite o script. Convenção:
  metros, base em y = 0, frente para +Z, objetos nomeados, normais e UV em todos os vértices,
  triângulos anti-horários (o script corrige pela normal). Obstáculos têm exatamente as medidas de
  `OBSTACLE_SIZE`.
- Personagem (animação esquelética, 2026-12-07): **assets de terceiros, CC0**, não mais malha autoral —
  `data/kaykit/protagonists/Protagonist_B.glb` ("guri", índice 0, padrão) e `Protagonist_A.glb` ("guria",
  índice 1) do KayKit Mystery Monthly Series 5 (Kay Lousberg) + `protagonist_texture.png` + `License.txt`, e os
  clipes de `data/kaykit/character-animations/` (KayKit Character Animations 1.1: `Rig_Medium_MovementBasic.glb`,
  `_MovementAdvanced.glb`, `_General.glb`), todos **sem modificação** (fontes em `data/FONTES.txt`). A
  escolha é no menu (botão "Personagem: Guri/Guria", veja "GUI"); o esqueleto tem 23 juntas e os dois têm os
  mesmos nomes. Os `.glb` são lidos **em tempo de execução** por `gltf_character.cpp` (cgltf, `third_party/cgltf`,
  MIT) e a pose é montada **por código nosso** a cada quadro (`player_pose.cpp` + `skeleton.cpp`); a translação da
  raiz dos clipes é descartada (o corpo anda pela pista, não pelo clipe) e o *skinning* é feito no vertex shader
  (`skinned`, `bone_matrices`, veja "Contrato C++ ↔ GLSL"; vale também no passe de sombra). A pose é calculada
  **uma vez por quadro** (`ComputePlayerFrame()`, antes do passe de sombra). Tamanho: os dois são desenhados
  com `PLAYER_DRAW_HEIGHT` = 1.26 m (`PlayerModelScale`; a caixa de colisão continua com 1.8 m), centrados em
  z por personagem (`PlayerDrawCenterZ`: 0.16 guri, 0.34 guria, unidades do modelo). O modelo olha para +Z, por
  isso `PLAYER_MODEL_YAW = π`; o UV do glTF tem a origem no alto (o v é invertido ao montar o VAO).
  **Corrida**: "Running_A" 0–0.8 s = uma volta da fase `g_RunPhase / 2π` (`g_RunPhase` acumula
  `RUN_CYCLE_PER_METER·speed·dt`); no MENU ela anda com `PLAYER_START_SPEED` (corre no lugar). **Pulo**:
  "Jump_Start", "Jump_Idle" e "Jump_Land" em trechos (`JUMP_AIR_*`, misturados nas emendas) amostrados pela fase
  u = (v0 − vy)/(2·v0) (`JumpAirPhase`: 0 na decolagem, 0.5 no topo, 1 de volta à altura; serve para o pulo
  do tênis e para quem cai de um teto, que começa em 0.5), com avanço limitado a `JUMP_PHASE_MAX_RATE` (o teto do
  túnel e o rolamento no ar não fazem a pose saltar); o pouso toca por `JUMP_LAND_TIME` (0.25 s). `JumpAnim`
  (`g_JumpAnim`, avançado só em PLAYING) guarda decolagem/pouso. No ar, no pouso e no desvio o `lift` do corpo é
  calculado dos vértices dos pés (osso `foot.*`/`toes.*`, skinning na CPU: o pé mais baixo fica no chão); as trocas
  corrida → voo → pouso → corrida são misturas curtas (`JUMP_*_BLEND`, `BlendPoses`). **Troca de faixa**:
  "Dodge_Left"/"Dodge_Right" (0–0.2 s) amostrados em |inclinação| e misturados com a corrida; `LaneAnim`
  (`g_LaneAnim`) leva a inclinação a ±1 enquanto o jogador anda para a faixa alvo e de volta a 0 depois, a no máximo
  `LANE_LEAN_RATE` (10/s; trocar de lado no meio passa por 0). O modelo é girado 180°, então x menor na pista =
  esquerda do personagem = `Dodge_Left`. **Game over**: "Death_A" (0–0.6 s, `DEATH_DURATION`) cai de costas;
  `g_DeathTime` conta só em GAME_OVER; nos primeiros `DEATH_BLEND_TIME` s sai da pose em que estava (cambalhota
  inclusive: o giro volta a 0 pelo caminho curto e o vértice mais baixo já girado vai ao chão, então o corpo nunca
  afunda — `Test_FeetNotBelowGround`); morto no ar, o desenho cai até `Game::GroundHeight()` com a gravidade (a
  lógica continua congelada). A janela de fim de jogo fica no alto da tela (`GuiBeginCentered(..., top_margin)`)
  para a queda aparecer embaixo dela. **Rolamento = cambalhota procedural** (sem clipe): encolhe (pose `Jump_Start`
  em `TUCK_CLIP_TIME` + giros extras de coxas, joelhos, braços e cabeça com `RotateJointInModelSpace`), gira 360°
  para a frente em torno do eixo X do modelo e estica de volta ao longo de `ROLL_DURATION` (fases `ROLL_TUCK_*`,
  `ROLL_SPIN_*`), em torno do centro da "bola". Só desenho: a colisão segue a caixa de `PLAYER_ROLL_HEIGHT`;
  `Test_RollBallRadius`: a bola do guri cabe em 0.533 m (topo 1.066 m) e passa sob a barreira alta (vão de 1.1 m);
  a da guria tem 0.587 m (topo 1.117 m, encosta ~2 cm na viga só visualmente).
- Postes: `light-curved` com a cabeça em `LAMP_MODEL_HEAD` (coordenadas do modelo);
  `LampHeadPosition()` dá o centro da cabeça no mundo, usado **tanto** para a luz pontual quanto
  para o bloco emissivo `LAMP`.
- `bunny.obj`, `sphere.obj` e `plane.obj` do código base foram removidos (Tarefa 7.1b); `cube.obj` foi escrito para o
  trabalho. Texturas do Poly Haven além do chão/trilhos: `red_brick` (portais dos túneis e paredes dos prédios de
  tijolo), `castle_wall_slates` (abóbada dos túneis) e `stone_wall` (muros) — os OBJ do túnel e do prédio de tijolo
  têm UV em metros/2, não usam o atlas (as vidraças e o acabamento do prédio usam).

### Matemática e câmera

Além da proibição do item 6, note que `near`/`far` são **negativos** no sistema de coordenadas da
câmera (`nearplane = -0.3f`, `farplane = -250.0f`; o near maior dá precisão ao Z-buffer para
dormentes/trilhos rentes ao chão), e que as matrizes de `matrices.h` são escritas em row-major no código mas
armazenadas column-major.

A câmera é a `ThirdPersonCamera` (`include/camera.h`): `Snap(track, s, x, in_tunnel)` no início
da corrida e `Update(track, s, x, in_tunnel, dt)` a cada quadro; `Pose()` dá posição/view/up para
`Matrix_Camera_View()`. Fica sobre a pista 6 m atrás (em s − 6) e 3.5 m acima (4 m e 2.2 m no
túnel), olha para o ponto da pista em s + 4 (+ up·1) — nas curvas o view vector é a corda entre
os dois pontos e gira sem tranco nas junções —, segue 1/3 do deslocamento lateral e suaviza com
`1 - exp(-6·dt)` no referencial da pista. **Desvio de obstáculos** (2026-12-07, bug: no túnel, com o jogador numa
faixa externa e um trem na do meio, a câmera a 2.2 m e a 1/3 da lateral ficava dentro do trem): `Snap`/`Update`
recebem as caixas dos obstáculos (`CameraObstacleSolids()` em `main.cpp`, via `ObstacleParts`) e
`CameraLateralClearOf()` empurra o alvo lateral para a borda livre mais próxima das caixas (infladas por
`CAMERA_SOLID_CLEARANCE` = 0.5 m) que cruzam `[câmera, jogador + CAMERA_SOLID_LOOKAHEAD (14 m)]` na altura da
câmera (±`CAMERA_SOLID_VERTICAL_CLEARANCE` = 0.25 m: fora do túnel, a 3.5 m, o teto do trem a 3.2 m não conta);
depois da suavização, a lateral nunca fica a menos de `CAMERA_SOLID_MIN_CLEARANCE` (0.35 m) de uma caixa no
ponto da câmera. Testes: `Test_CameraAvoidsTrainInTunnel` e o E2E `tunnel_train_camera`. Objetos na pista usam a matriz
`T(frame.position + right·x + up·y) · R_y(heading) · <modelo>`; `Matrix_OnGround()` encaixa a
AABB de um OBJ com a base em y = 0. `PushMatrix()`/`PopMatrix()` implementam uma pilha de
matrizes de modelagem para hierarquias de objetos.

**Câmera livre (Tarefa 5.1, `FreeCamera` em `camera.h/.cpp`):** `C` (em `HandleKey()`) alterna
`PLAYING` ↔ `FREE_CAMERA`. Ao entrar, `StartAt(g_Camera.Pose())` e o cursor é capturado
(`GLFW_CURSOR_DISABLED`, movimento bruto se houver; o 1º evento após a captura é ignorado); ao sair,
`g_Camera.Snap(...)` restaura a 3ª pessoa e o jogo continua de onde parou (`Game::Update` só avança
em `PLAYING`; moedas, trens e passada também ficam parados). O mouse gira sem precisar de botão
(`Look(dx, dy)`, 0.003 rad/px, yaw = convenção de heading da pista, pitch ±89°); `Move((direita,
cima, frente), dt)` a 10 m/s, normalizado, com "frente" incluindo o pitch e "cima" = Y do mundo.
As teclas seguradas ficam em `g_KeyHeld[]` (atualizada por `HandleKey()` em PRESS/RELEASE, vale
também no E2E) e o movimento é aplicado todo quadro com `dt`. Limitação aceita: o cenário só é
gerado ao redor do jogador (≈ −20…+150 m), então voar para longe mostra só o chão até o horizonte
(`DrawGroundPlane`) e a névoa; o escurecimento do
túnel usa a posição da câmera livre (`PointInsideTunnel`, em `collisions.cpp`: ponto de mundo dentro da abóbada, com `TunnelCeilingHeight`). O E2E injeta o mouse pelos campos
`mouse_dx/mouse_dy` de `AutotestStep` (cenário `free_camera`, que sobe 3 m com Espaço antes do W para não bater no jogador).

**Colisão da câmera livre** (2026-11-04, pedido da dupla): a câmera é uma esfera de `FREE_CAMERA_RADIUS` (0.5 m,
cobre os cantos do plano near). A cada quadro em `FREE_CAMERA`, `CollectFreeCameraSolids()` (`main.cpp`) refaz a
lista de caixas sólidas em coordenadas de pista do trecho visível: prédios (`BuildingCollisionBox`, AABB do modelo
na escala do desenho), muros e postes (`AppendSceneryCollisionBoxes`, `scenery.cpp`: haste + braço com a cabeça),
partes dos obstáculos (`ObstacleParts`) e o jogador (`PlayerBox`). `FreeCameraBlocked()` (`collisions.cpp`)
projeta a posição de mundo na pista (`Track::WorldToTrack`: inverso exato de `FrameAt` em retas e curvas, até
`FREE_CAMERA_TRACK_REACH` = 30 m da pista; mais longe só há o chão) e testa chão (centro abaixo do raio), as caixas
(`SphereIntersectsAABB`) e a casca/portais dos túneis (`SphereHitsTunnel`, pela seção exata). `FreeCamera::Move(dir,
dt, blocked)` (`camera.cpp`) anda em sub-passos de no máximo `FREE_CAMERA_COLLISION_STEP` (0.1 m) e eixo a eixo do
mundo (x, z, y), descartando o eixo bloqueado: a câmera desliza ao longo de paredes e do chão. Começando dentro de algo
(pose posta por `StartAt`, ex.: `visual_audit`), anda livre até sair. Os prédios em curvas são caixas em
coordenadas de pista (levemente "curvadas" em relação ao modelo rígido: erro < 0.25 m, dentro do raio).
Testes: `Test_WorldToTrackRoundTrip`, `Test_FreeCameraBlocked`, `Test_FreeCameraSlides` e o E2E `free_camera_collision`.

### Estado e entrada

Todo o estado da aplicação são variáveis globais `g_*` mutadas pelos callbacks do GLFW (o estado
do jogo fica em `g_Game`). Controles atuais (só ao pressionar, sem repetição): `←`/`→` ou
`A`/`D` trocam de faixa; `↑`, `W` ou `Espaço` pulam; `↓` ou `S` rolam; `P` ou `ESC` pausam e
continuam (**`ESC` não fecha mais o programa**: sair é pelo botão "Sair" do menu); no MENU,
`Enter` (ou `Espaço`) equivale a "Jogar"; no GAME OVER, `Enter` (ou `Espaço`) equivale a "Jogar
de novo"; `H` liga e desliga o texto de depuração (velocidade, faixa, FPS; **começa desligado**; nunca no MENU — o HUD de
pontos/moedas/distância e os tempos dos power-ups ativos fica sempre visível); `C` liga/desliga a
câmera livre (jogo congelado; com ela ativa: mouse olha, `W`/`A`/`S`/`D` movem, `Espaço` sobe,
`Shift` desce, `C` volta ao jogo, `P`/`ESC` sai dela direto para a pausa); `R` recarrega shaders.
Fora da câmera livre o mouse só clica nos botões da GUI. Todo atalho precisa acabar documentado
no manual dentro do `README.md` — **inclusive o botão "Personagem: Guri/Guria" do menu** (a dupla precisa citá-lo
no manual do `README.md`; a IA não escreve o README).

**GUI (Tarefa 6.2, Dear ImGui v1.92.9b em `third_party/imgui/`, licença MIT, cada arquivo com
`// FONTE:` no topo).** Tudo em `main.cpp`: `Gui_Init()` (chamado depois dos `glfwSet*Callback`,
com `ImGui_ImplGlfw_InitForOpenGL(window, true)`: o backend encadeia os nossos callbacks e os
chama primeiro, então o `KeyCallback` com o `Correcao_KeyCallback` segue valendo;
`io.IniFilename = NULL`, fonte vetorial embutida `AddFontDefaultVector()` a 18 px, estilo escuro
com botões laranja) e `Gui_Frame()` (a cada quadro, depois da cena 3D: escala estilo e fonte pela
altura da janela, 600 px = 1x, entre 0.5x e 2x — abaixo de 300 px as janelas centralizadas ganham rolagem e
nunca passam da tela (Tarefa 7.1b), e desenha conforme `g_Game.mode`: `MENU` → título "RAIL
RUSH", "Jogar", **"Personagem: Guri" / "Personagem: Guria"** (o rótulo é o personagem atual; o clique troca para o outro, `SelectPlayerCharacter()`, e zera o estado de animação), "Controles" (troca o menu por uma tela só com a lista e "Voltar"; `Esc` também volta — assim "Sair" nunca fica logo abaixo da lista), "Sair"; o menu principal é uma janela **ancorada à esquerda** (`GuiBeginLeft()`, sem escurecer a cena) e a câmera do MENU é a **vitrine** (`MenuShowcasePose()`: à frente do jogador, olhando de volta para ele, que fica no terço direito da tela correndo no lugar; só no MENU: a 3ª pessoa e a câmera livre não mudam); `PLAYING` → HUD
transparente no canto superior esquerdo; `PAUSED` → HUD + "Continuar", "Reiniciar", "Menu";
`FREE_CAMERA` → aviso no topo; `GAME_OVER` → pontos, moedas, distância, "Jogar de novo", "Menu", numa janela no alto da tela).
A cena continua sendo desenhada atrás (escurecida) e congelada. O jogo abre em `MENU` (`main()`
põe `g_Game.mode = MENU` fora do autotest; `Game()`/`Reset()` continuam deixando `PLAYING`).
**Cada corrida nova tem semente nova** (revisão final, item 1): fora do autotest, `RestartRun()` (usado por
"Jogar de novo", "Reiniciar" e Menu → "Jogar") chama `Game::Reseed(NextRunSeed())` (relógio + `glfwGetTime` +
contador; `Reseed` troca a semente e chama `Reset()`, mantendo `spawn_enabled`/`ramps_enabled`/`powerups_enabled`);
no autotest continua `Reset()` com a semente fixa 12345. **Perder o foco ou minimizar a janela** em `PLAYING`
ou `FREE_CAMERA` chama `PauseRun()` (`glfwSetWindowFocusCallback`/`glfwSetWindowIconifyCallback`, registrados
antes do `Gui_Init`; ao voltar continua pausado).
As ações dos botões são funções compartilhadas com os atalhos: `StartRunFromMenu()`,
`PauseRun()`, `ResumeRun()`, `GoToMenu()` (corrida nova ao fundo), `RestartRun()`,
`EnterFreeCamera()/LeaveFreeCamera()`. Na pausa ficam parados jogador, relógio, trens, porco,
partículas, giro das moedas/power-ups e a câmera de 3ª pessoa. `HandleKey()` ignora a tecla nas
telas de GUI se `io.WantCaptureKeyboard` (hoje nunca: não há campo de texto nem navegação por
teclado, é só rede de segurança) e `CursorPosCallback()` só gira a câmera livre (sem consultar
`WantCaptureMouse`: o HUD e a dica são `NoInputs`). Na pausa o escurecimento do túnel congela (`dt = 0`). Botões são criados por
`GuiButton()`, que guarda o retângulo de cada um (por rótulo) para o clique do E2E.

`Correcao_KeyCallback()` (`src/correcao.cpp`) deve continuar sendo o primeiro comando de
`KeyCallback()`: `Shift+0..9` encerra o processo com código `100+N` para a correção automatizada.
Não altere esse trecho. O restante do tratamento de teclas fica em `HandleKey()` (chamada logo
em seguida pelo `KeyCallback()`), que o harness E2E também usa; novos atalhos entram em `HandleKey()`.

---

## Controles (para o manual do README)

Lista final de atalhos, para a dupla escrever o manual do `README.md` (a IA não escreve o README):

| Tecla / ação | O que faz |
|---|---|
| `←` / `→` ou `A` / `D` | troca de faixa (esquerda / direita; faixas -1, 0, 1) |
| `↑`, `W` ou `Espaço` | pula (com o tênis, pula mais alto e passa por cima de placas) |
| `↓` ou `S` | rola (passa sob a barreira alta e a placa) |
| `P` ou `ESC` | pausa / continua (`ESC` **não** fecha o programa; sair é pelo botão "Sair" do menu); na tela "Controles" do menu, `ESC` volta ao menu |
| `Enter` (ou `Espaço`) | no menu: "Jogar"; no game over: "Jogar de novo" |
| `C` | liga / desliga a câmera livre (jogo congelado) |
| câmera livre: `W` `A` `S` `D` | voa para frente / esquerda / trás / direita (10 m/s) |
| câmera livre: `Espaço` / `Shift` | sobe / desce |
| câmera livre: mouse | gira o olhar (cursor capturado; sem botão) |
| câmera livre: `C`, `P` ou `ESC` | volta ao jogo (`C`) ou vai direto para a pausa (`P`/`ESC`) |
| `H` | liga / desliga o texto de depuração (velocidade, faixa, FPS); começa desligado |
| `R` | recarrega os shaders do disco (`src/shader_*.glsl`) sem recompilar |
| mouse | clica nos botões do menu, da pausa e do game over |
| mouse: botão "Personagem: Guri/Guria" (menu) | escolhe o personagem (guri = Protagonist_B, guria = Protagonist_A); vale para a próxima corrida e já aparece correndo na vitrine do menu. **A dupla precisa incluir esse botão no manual do `README.md`** |
| (trocar de janela / minimizar) | pausa a corrida (continua pausada ao voltar) |

HUD (pontos, moedas, distância, tempos dos power-ups) sempre visível durante a corrida. Power-ups:
ímã (puxa moedas), tênis (pulo 1.5x), multiplicador x2 (pontos das moedas) e cofrinho (porco voador
em Bézier solta moedas), 10 s cada, renovam ao pegar de novo.

## Limitações conhecidas

- O cenário (prédios, postes, túneis, trilhos) só existe em ≈ −20…+150 m ao redor do jogador: voar
  longe com a câmera livre mostra só o chão até o horizonte e a névoa.
- O tênis permite pular por cima das placas (apogeu ~4.5 m), por desenho.
- Braços e pernas balançando (e, na guria, o coque do cabelo) saem da caixa de colisão: ela segue o tronco, a
  cabeça com o boné e a mochila (0.42 × 0.45 m), então numa raspada lateral o braço pode entrar na parede de um
  trem antes do game over. O coque da guria passa ~0.245 m atrás da caixa (`PlayerDrawCenterZ` põe a frente da
  cabeça dentro dela).
- A caixa de colisão do jogador ficou mais funda (0.27 → 0.45 m de meia-profundidade): a morte de frente
  contra trens e barreiras acontece mais cedo que antes da animação esquelética.
- Rolamento da guria: a bola da cambalhota tem 0.587 m (topo 1.117 m) e encosta ~2 cm na viga da barreira alta
  (vão de 1.1 m) só visualmente; a colisão segue a caixa de `PLAYER_ROLL_HEIGHT`. A do guri cabe (0.533 m).
- Game over: a pose de queda (vários vértices varridos por quadro, para o corpo não afundar) custa ~3.6 ms por
  quadro no build `-g` enquanto a tela de fim de jogo aparece; fora do `perf_heavy`, sem efeito na jogabilidade.
- Janelas muito estreitas e altas podem fazer o painel do menu (à esquerda) e o personagem da vitrine (no terço
  direito) se sobreporem.
- Esta etapa (animação esquelética) foi verificada **só no macOS**; Windows (MinGW) e Linux precisam ser
  conferidos de novo pela dupla (`logic_tests` e `bash tests/run_e2e.sh`).
- O build padrão do CMake é Debug (~140 fps no cenário mais pesado numa GTX 1070); para a
  apresentação use `-DCMAKE_BUILD_TYPE=Release` (~580–650 fps).
- Só as 8 luzes pontuais mais próximas iluminam; a 8ª costuma ficar com peso perto de 0 (fade da
  revisão final), então na prática são ~7 luzes fortes por quadro.
- Windows App Control pode bloquear um `.exe` recém-linkado ("Permission denied"): toque num `.cpp`
  e recompile.
- MSVC nunca foi compilado (sem máquina disponível); o Linux foi verificado só num
  contêiner Ubuntu 24.04 (compila, linka, passa nos `logic_tests` e roda o E2E `smoke` sob Xvfb + Mesa; o jogo
  completo só foi jogado e inspecionado no Windows).
- Em Release o `stb_image.h` (vendorizado, não editável) gera um aviso `-Wstringop-overflow` do GCC.

---

## Áreas que não devem ser editadas

- `include/glm/`, `include/glad/`, `include/GLFW/`, `include/KHR/`, `include/stb_image.h`,
  `include/tiny_obj_loader.h`, `include/dejavufont.h` — dependências vendorizadas.
- `third_party/cgltf/` — cgltf v1.15 (MIT) vendorizado; só a 1ª linha, com o `// FONTE:`, foi acrescentada.
- `data/kaykit/` — modelos, animações, textura e licenças da KayKit (CC0) sem modificação (os `.glb` são lidos
  como estão; para trocar, substitua pelo mesmo pacote e ajuste `data/FONTES.txt`).
- `lib-*/` — binários pré-compilados da GLFW por toolchain.
- `third_party/imgui/` — Dear ImGui v1.92.9b vendorizado sem alterações (só o comentário
  `// FONTE:` na 1ª linha de cada arquivo). Para atualizar, troque todos os arquivos pela mesma
  release e ajuste a versão no `CMakeLists.txt` e aqui.
- `src/correcao.cpp` e sua chamada em `KeyCallback()` — correção automatizada.
- `src/buildtriangles.cpp` — resquício de laboratório anterior; não é compilado por nenhum build.

`bin/` e `build/` são ignorados pelo git.

---

## Entrega final (11/12/2026)

ZIP no Moodle contendo `metadados-entrega.json` com as chaves `titulo_trabalho`,
`git_hash_commit_final`, `url_github`, `periodo_letivo` (`2026/2`), `local_do_video` e
`integrantes` (array com `nome`, `cartao_ufrgs`, `turma`, `nome_de_usuario_no_github`, `email`) —
formato exato no `ordem-trabalho.md`. Mais: vídeo de 3 a 5 minutos e `README.md` no GitHub com
descrição da aplicação, funcionalidade extra, contribuições de cada integrante, parágrafo de
análise crítica do uso de IA, ≥2 imagens, manual de uso e instruções de compilação.

Imagens da especificação estão em `images/spec/` (`image1.png`, `image2.png`, `image3.png`).
