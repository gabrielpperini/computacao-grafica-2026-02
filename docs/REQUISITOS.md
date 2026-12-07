# Rail Rush — o que foi feito para cada requisito do trabalho

Mapa de cada exigência do enunciado (`ordem-trabalho.md`) para o que foi implementado e onde isso está no
código. Serve de roteiro para a avaliação parcial, a apresentação e a escrita do `README.md` (que a dupla
escreve à mão: o enunciado proíbe IA no relatório). Estado em 2026-11-04.

Legenda: ✅ atendido · ⚠️ atendido, mas com algo para a dupla conferir · ⏳ pendente (entrega humana)

---

## 1. Requisitos de Computação Gráfica

### 1.1 Malhas poligonais complexas ✅

- **Modelos de terceiros (Kenney, CC0)**, em `data/kenney/`, carregados sem modificação:
  - personagem articulado (Blocky Characters, 6 partes: pernas, tronco, braços, cabeça);
  - trem de metrô com 3 carros (Train Kit, ~2–2.5 mil triângulos cada);
  - 6 prédios (City Kit Commercial, 2.2–3.6 mil triângulos);
  - poste de luz curvo (City Kit Roads).
- **Modelos procedurais** gerados por `tools/gen_models.py` (só stdlib do Python), em `data/procedural/`:
  barreiras baixa e alta, placa, moeda com aro, ímã, tênis, ficha x2, cofrinho, porco voador (~3.9 mil
  triângulos), módulo de abóbada e portal do túnel, rampa (estrutura metálica + tábuas) e prédio de tijolo
  de 2–4 andares com janelas recuadas.
- Pipeline de carga: `LoadObjToScene` → tinyobjloader → `ComputeNormals` →
  `BuildTrianglesAndAddToVirtualScene` (VAO/VBO/EBO + AABB) → `g_VirtualScene` (`src/main.cpp`).

### 1.2 Transformações geométricas controladas pelo usuário ✅

- O jogador é transformado a partir do teclado: troca de faixa (translação lateral), pulo (translação
  vertical), rolamento (escala achatando o modelo).
- Animação hierárquica: braços e pernas giram em torno do ombro/quadril com uma pilha de matrizes
  (`PushMatrix`/`PopMatrix`, `DrawPlayer()` em `src/main.cpp`), conforme o personagem corre, pula ou rola.

### 1.3 Matrizes Model, View e Projection próprias ✅

- Todas as matrizes vêm de `include/matrices.h` (`Matrix_Translate`, `Matrix_Scale`, `Matrix_Rotate_*`,
  `Matrix_Camera_View`, `Matrix_Perspective`, ...).
- Nenhuma função proibida (`glm::lookAt/perspective/rotate/scale/translate`, `gluLookAt`, ...) aparece no
  código do projeto — GLM é usado só pelos tipos (`glm::vec4`, `glm::mat4`) e `glm::value_ptr`.
- Objetos sobre a pista usam `T(frame.position + right·x + up·y) · R_y(heading) · modelo`, com o
  referencial `FrameAt(s)` da pista (`src/track.cpp`).

### 1.4 Duas câmeras consideravelmente distintas ✅

1. **Câmera em 3ª pessoa look-at** (`ThirdPersonCamera`, `src/camera.cpp`): 6 m atrás e 3.5 m acima do
   jogador, olhando para um ponto à frente na pista; segue as curvas, suaviza com `1 - exp(-6·dt)`, sobe
   com o chão (rampas, teto do trem) e, dentro dos túneis, desce para 2.2 m e se aproxima (sem tocar o teto).
2. **Câmera livre "fly"** (`FreeCamera`, `src/camera.cpp`): tecla `C`; jogo congelado; mouse gira o olhar
   (pitch limitado a ±89°), WASD/Espaço/Shift voam a 10 m/s. Tem colisão com o cenário (esfera de 0.5 m
   que desliza ao longo de paredes e do chão — `FreeCameraBlocked`, em `src/collisions.cpp`).

### 1.5 Instâncias (≥ 2 Model matrices sobre o mesmo VAO) ✅

Cada modelo é carregado uma vez e desenhado várias vezes com `model` diferente: moedas, barreiras, placas,
carros do trem, prédios (6 modelos Kenney + 3 de tijolo em ~28 posições), postes, módulos do túnel (um a
cada 4 m), portais e power-ups.

### 1.6 Testes de intersecção com propósito, em `src/collisions.cpp` ✅

Todos os testes moram em `src/collisions.cpp`; `game.cpp` e `main.cpp` só chamam. Cada um tem uso no jogo:

| Teste | Função | Propósito |
|---|---|---|
| AABB × AABB (com caixa varrida) | `AABBIntersectsAABB`, `SweepAABB`, `SweepAABBAlongZ` | jogador × obstáculos → game over, sem tunneling mesmo com trens vindo na direção dele |
| Esfera × AABB | `SphereIntersectsAABB` | coleta de moedas e power-ups |
| Esfera × esfera | `SphereIntersectsSphere` | alcance do ímã puxando moedas |
| Altura da rampa | `RampHeightUnder`, `RampHeightAt` | o jogador sobe a rampa até o teto do trem |
| Pouso / apoio no teto | `LandsOnTop`, `StandsOnTop` | andar sobre trens sem morrer |
| Teto do túnel | `CeilingPenetration`, `TunnelApproachCeiling` | a cabeça não atravessa a abóbada |
| Parada do trem móvel | `StopBehindAlongZ` | trem para antes de outro obstáculo da faixa |
| Sobreposição no spawn | `SpanTouchesBoxAlongZ`, `PointNearBoxAlongZ` | geração sem objetos encavalados |
| Câmera livre × cenário | `FreeCameraBlocked`, `SphereHitsTunnel`, `PointInsideTunnel` | a câmera não atravessa prédios, trens, chão nem túnel |

### 1.7 Iluminação não-trivial em todos os objetos ✅

- **Blinn-Phong** (ambiente + difuso + especular) com sol direcional e até 8 luzes pontuais (postes e
  luminárias dos túneis, atenuação quadrática, troca suave entre as 8 mais próximas).
- **Phong** (por fragmento) em todos os objetos e **Gouraud** (por vértice) nas moedas — os dois modelos de
  interpolação vistos em aula (`src/shader_fragment.glsl`, `src/shader_vertex.glsl`).
- Material por tipo de objeto (`MaterialFor()` em `main.cpp`); dentro dos túneis o sol e o céu não chegam
  (`SkyVisibility()` no shader) e a cena escurece suavemente com a câmera lá dentro.

### 1.8 Texturas em todos os objetos (≥ 3 imagens) ✅

- **12 imagens** distintas: terreno, brita, madeira dos dormentes, metal dos trilhos, tijolo, pedra dos
  muros, pedra da abóbada (Poly Haven, CC0), colormaps/skin da Kenney e o atlas procedural.
- Vários mapeamentos: UV do OBJ, planar XZ em coordenadas de mundo, planar pela AABB, esférico e por face
  (`UV_BOX`) — este último evita tijolos esticados nos prédios escalados.
- **Nada esticado**: densidade fixa por metro; nas curvas, o chão usa UV de mundo e os trilhos o
  comprimento de arco (Tarefa 7.1b).

### 1.9 Curva de Bézier cúbica ✅

- `include/bezier.h`, `src/bezier.cpp`: `CubicBezier()` (forma de Bernstein, implementação própria) e
  `CubicBezierTangent()` (derivada).
- Ao pegar o **cofrinho**, um **porco voador** percorre uma Bézier cúbica (4 pontos de controle relativos
  ao jogador), orientado pela tangente, batendo as asas e soltando moedas que caem na pista
  (`Game::pig`, `DrawFlyingPig()`). O 1º power-up de cada corrida é sempre o cofrinho (a partir de 150 m),
  para garantir que o porco apareça na demonstração.

### 1.10 Animação baseada no tempo ✅

- `ComputeFrameDt()` (`main.cpp`) e `ClampFrameDt()` (`game.cpp`): todo movimento usa `dt` real,
  limitado a `MAX_DT` (NaN/negativo/zero viram 0).
- Jogador, câmeras, trens móveis (`velocity * dt`), porco, partículas, giro das moedas e passada do
  personagem acumulam `dt`. Pausa e câmera livre congelam o relógio do jogo.

### 1.11 Interação por mouse **e** teclado ✅

- **Teclado**: controles do jogador, pausa, câmera livre, recarga de shaders (`HandleKey()` em `main.cpp`).
- **Mouse**: gira o olhar na câmera livre (cursor capturado) e clica nos botões da GUI (menu, pausa, game over).

### 1.12 Interação em tempo real ✅

Medido no E2E `perf_heavy` (túnel + trens + 512 partículas + porco): Release ~580–650 fps e Debug
~140 fps numa GTX 1070; ~110 fps no build do `Makefile.macOS` (Apple Silicon). O cenário falha se a
média passar de 16 ms por quadro.

### 1.13 Objetivo e lógica de controle não-triviais ✅

Corredor infinito sobre trilhos: pista gerada em chunks (sempre há uma faixa livre), retas e curvas,
túneis, obstáculos para pular/rolar/desviar, trens parados e em movimento, rampas para subir nos trens,
moedas e pontuação, power-ups (ímã, tênis, multiplicador x2, cofrinho), estados de menu/jogo/pausa/fim de
jogo com reinício e semente nova a cada corrida.

---

## 2. Funcionalidades extras ✅

1. **Sistema de partículas** (`include/particles.h`, `src/particles.cpp`): explosão de faíscas ao coletar
   moeda/power-up; pool fixo de 512, gravidade, quique no chão, desenho como **billboards** (matriz montada
   com os eixos da câmera) com sprite procedural e blending aditivo.
2. **Interface gráfica com Dear ImGui** (`third_party/imgui/`, MIT): menu, tela de controles, pausa, game
   over e HUD (pontos, moedas, distância, tempo dos power-ups), adaptando a escala ao tamanho da janela.

Itens do SPEC também implementados: pista com curvas, túneis com iluminação própria, trens em movimento,
rampas, muros de pedra e prédios de tijolo, névoa por distância e chão até o horizonte.

---

## 3. Regras de processo do enunciado

| Regra | Situação |
|---|---|
| Só API gráfica de baixo nível | ✅ OpenGL 3.3 core + GLFW/GLAD; bibliotecas utilitárias: GLM (tipos), tinyobjloader, stb_image, Dear ImGui |
| Commits de IA com prefixo `IA: ` | ✅ 72 commits `IA:`; os 5 commits humanos (enunciado, SPEC, docs) estão separados |
| Prompts no repositório | ✅ `PROMPTS.md` + texto exato de cada brief/lista de correção em `docs/prompts/` |
| Código de terceiros marcado com `FONTE` | ✅ cada arquivo do Dear ImGui tem `// FONTE:` na 1ª linha; ⚠️ conferir se os wrappers `src/stb_image.cpp`, `src/tiny_obj_loader.cpp` e `src/glad.c` (vindos do código base da disciplina) precisam do comentário também |
| Assets com licença de redistribuição | ✅ todos CC0 (Poly Haven, Kenney) ou gerados pelo script; fontes em `data/FONTES.txt` |
| Testes de colisão em `collisions.cpp` | ✅ (seção 1.6) |
| Histórico incremental | ✅ 77 commits, uma tarefa do plano por vez (fases 0 a 7 de `docs/PLANO-IMPLEMENTACAO.md`) |
| Ambos os integrantes com commits | ⚠️ **hoje todos os commits são de "Gabriel Perini" / "Gabriel Prestes Perini"** — o outro integrante precisa ter commits próprios antes da entrega (a nota individual depende disso) |
| Compila e roda nas plataformas | ✅ Windows (MinGW, Debug e Release), Linux (Ubuntu 24.04 em Docker) e macOS (Apple Silicon); instruções em `COMPILACAO.md`. MSVC não testado |

---

## 4. Verificação automatizada

- **Testes de lógica** (`tests/logic_tests.cpp`, alvo CMake `logic_tests`): ~175 testes com `assert` dos
  módulos sem OpenGL (pista, colisões, jogo, câmera, cenário, partículas, Bézier), incluindo um piloto que
  segue a faixa segura em 30 sementes × 5 km sem nunca bater.
- **Testes E2E** (`src/autotest.cpp`, `bash tests/run_e2e.sh`): 34 cenários com o executável real, teclas e
  cliques injetados, screenshots e checagem de `glGetError` — entre eles `marathon` (600 s de jogo sem
  morte nem vazamento), `visual_audit` (18 poses rasantes caçando Z-fighting), `perf_heavy` e
  `free_camera_collision`.

---

## 5. O que falta (Tarefa 7.3 — entrega humana) ⏳

- [ ] Commits do segundo integrante no histórico.
- [ ] `README.md` escrito pela dupla (sem IA): descrição, funcionalidade extra, contribuição de cada um,
      parágrafo de análise crítica do uso de IA, ≥ 2 imagens, manual de uso (tabela de controles no
      `CLAUDE.md`) e instruções de compilação (base em `COMPILACAO.md`).
- [ ] Vídeo de 3 a 5 minutos.
- [ ] `metadados-entrega.json` com o hash do commit final (depois do `git push`).
- [ ] Apresentação de até 10 min (07 ou 09/12) — levar o build Release.
