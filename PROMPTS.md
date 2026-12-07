# Prompts utilizados

Registro dos prompts usados para gerar código/conteúdo com ferramentas de IA neste trabalho,
conforme exigido pelo enunciado (`ordem-trabalho.md`). Os commits correspondentes têm a mensagem
iniciada por `IA: `.

---

## 2026-10-07 — `CLAUDE.md` (arquitetura do projeto)

**Ferramenta:** Claude Code (Claude Opus 5)

**Prompt:**

> ja cria um claude.md analisando o repositorio

**Gerado:** primeira versão do `CLAUDE.md`, com comandos de build/execução nas três plataformas e
descrição da arquitetura do código base (pipeline de carga de OBJ, contrato C++ ↔ GLSL, câmera e
matrizes, estado global e callbacks de entrada).

---

## 2026-10-07 — `CLAUDE.md` (regras do enunciado)

**Ferramenta:** Claude Code (Claude Opus 5)

**Prompt:**

> avalia agora o ordem-trabalho e define todas as regras necessarias devida a ordem do trabalho
> feita pelo professor

**Gerado:** reescrita do `CLAUDE.md` acrescentando a seção de regras obrigatórias extraídas do
`ordem-trabalho.md` (convenção de commits `IA:`, registro de prompts, arquivos proibidos para IA,
comentários `FONTE`, APIs permitidas, funções de matriz proibidas, `collisions.cpp`, histórico do
Git), a tabela de prazos, o checklist de requisitos técnicos com o estado atual do código base e a
seção de entrega final.

---

## 2026-11-01 — `docs/PLANO-IMPLEMENTACAO.md` (plano de implementação)

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> le todo o repositorio e vamos comecar a executar, comeca criando um plano de implementacao e
> adicionando ele no repositorio, divide em fases bem definidas, coloca tudo numa pasta docs, faz
> referencia no claude.md

**Gerado:** `docs/PLANO-IMPLEMENTACAO.md` (plano em 8 fases, com arquitetura, interfaces, testes e
cronograma alinhado às avaliações parciais) e a seção "Plano de implementação" do `CLAUDE.md`.

---

## 2026-11-01 — Execução do plano por subagentes

**Ferramenta:** Claude Code (Claude Opus 5.5 como coordenador; subagentes Claude implementam e
revisam cada tarefa)

**Prompt:**

> por subagentes, vou te deixar a noite ligado, nao para por nada, vai comitando tudo na main, sem
> pr, se precisar adiciona testes unitarios e E2E pra garantir eficacia

**Como os commits seguintes foram gerados:** cada commit `IA: ...` a partir daqui implementa uma
tarefa de `docs/PLANO-IMPLEMENTACAO.md`. O coordenador extrai o texto da tarefa do plano e o
entrega a um subagente implementador junto com as restrições globais; um subagente revisor
confere o diff. O "prompt" de cada commit é, portanto:

1. este prompt do usuário (acima);
2. o texto **exato** entregue ao subagente, versionado em [`docs/prompts/`](docs/prompts/):
   `task-X.Y-brief.md` (contexto global do plano + texto da tarefa, gerado por `mkbrief.sh`),
   `env.md` (ambiente de build/teste/commit desta máquina), as listas `task-7.1a-fixlist.md`,
   `task-7.1b-fixlist.md`, `task-7.2-extra.md` e `final-fixlist.md` (+ `final-wave-dispatch.md`),
   e as instruções dos revisores (`reviewer-instructions.md`, `rereview-instructions.md`);
3. as decisões do coordenador repassadas nos despachos (`docs/prompts/rulings.md`);
4. nas rodadas de correção pós-revisão, os achados enviados ao implementador
   (`docs/prompts/rodadas-de-correcao.md`).

Cada commit cita a tarefa no corpo (`Tarefa X.Y`, ou `Revisão final, item N` na onda final).

**Primeiro ajuste (este commit):** plano ganhou a Tarefa 0.3 (harness E2E com `--autotest`) e a
regra de obtenção de assets CC0/procedurais na Tarefa 3.2.

**Tarefa → commits (Tarefa 7.2, rastreabilidade):** todos os commits `IA: ...` das tarefas
executadas até aqui, com o hash curto. **Se o histórico for reescrito (rebase, squash, amend),
regenere esta tabela** com `git log --format='%h %s%n%b'` (o corpo de cada commit cita a tarefa). Cada commit cita a tarefa no corpo da mensagem
(`git log --grep "Tarefa 4.4"` lista os de uma tarefa). O prompt de cada um é o prompt desta
entrada mais o texto da tarefa em `docs/PLANO-IMPLEMENTACAO.md`; as Tarefas 7.1a e 7.1b têm a
lista de correções entregue ao implementador copiada na íntegra no próprio plano (subseções da
Tarefa 7.1).

| Tarefa | Commits (hash curto) |
|---|---|
| Plano (antes das tarefas) | `3c39030`, `9b4128c` |
| 0.1 | `f2df87b` |
| 0.2 | `9cb312b` |
| 0.3 | `e84b581` |
| 1.1 | `1b2bddd` |
| 1.2 | `44dff4b` |
| 1.3 | `16cf775`, `8e56b07` |
| 2.1 | `8ccfca1` |
| 2.2 | `683b2de` |
| 3.1 | `5fe2ec3` |
| 3.2 | `95d62da`, `57ed74b` |
| 4.1 | `d39be0e` |
| 4.2 | `5d181c7` |
| 4.3 | `cf248b6` |
| 4.4 | `009e36f`, `9eebfb6`, `1596faa` |
| 5.1 | `a20ab65`, `1e6efda` |
| 5.2 | `91d5de2` |
| 5.3 | `dc626a0`, `24763d1` |
| 6.1 | `7f491a3` |
| 6.2 | `96e110c`, `f4b6158` |
| 7.1a | `b62aeb7`, `041df36`, `8c5d68c`, `99504ef`, `7548316`, `a917cea`, `ad46e51`, `f97c1b6`, `c03ed66`, `e139af5` |
| 7.1b | `7321849`, `046ce1e`, `cc37c90`, `c4da3e6`, `8d6cc85`, `7576b9f`, `af91574`, `47fdc05`, `3e6c56b`, `1cb2e11`, `dbbba11`, `31e4706`, `582bfc4` |
| 7.2 | `c3d7efb` e os demais commits `Tarefa 7.2` (`git log --grep "Tarefa 7.2"`) |
| Revisão final (onda de correção, `docs/prompts/final-fixlist.md`) | `ccbfb4d`, `9ccc85e`, `1b128a5`, `42861b8`, `f326a9b`, `f0ada16`, `7faa9b6`, `2bda2c9`, `a44a4eb`, `92c6297` e os seguintes com `Revisão final` no corpo (`git log --grep "Revisão final"`: docs/prompts, CLAUDE.md) |

---

## 2026-11-04 — Build e execução no macOS

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> le todo o repo, valida oq foi feito, baixa todas ferramentas necessarias pra gente rodar e me da o
> comando pra rodar o jogo

**Gerado:** primeira compilação real no macOS (Apple Silicon). Correções: caminho da GLFW do
Homebrew no `Makefile.macOS` (`/opt/homebrew/lib`); viewport inicial pelo tamanho do framebuffer
(`glfwGetFramebufferSize`, em `main.cpp`), que no Retina é o dobro da janela; `CLAUDE.md` e
`COMPILACAO.md` passam a registrar o macOS como testado.

---

## 2026-11-04 — Tela "Controles" separada no menu

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> vamos fazer um ajuste no menu, nao quero que seja um accordion a parte dos controles, toda hora eu
> clico sair achando que vou sair dos controles e saio do jogo, ajusta isso pra mim

**Gerado:** "Controles" troca o menu por uma tela própria (`Gui_MenuControls()` em `main.cpp`) com
a lista e só o botão "Voltar" (`Esc` também volta); cenários E2E `menu_pause` e `gui_small_window`
ajustados; `CLAUDE.md` atualizado.

---

## 2026-11-04 — Colisões da câmera livre

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> pode comitar e depois ja segue pra fazer um ajuste que a camera livre tem que ter colisoes

**Gerado:** a câmera livre vira uma esfera que não atravessa o chão, prédios, muros, postes, trens,
barreiras, rampas, o jogador e as paredes/portais dos túneis, deslizando ao longo do que encosta:
`Track::WorldToTrack` (`track.cpp`), `SphereHitsTunnel` e `FreeCameraBlocked` (`collisions.cpp`),
`FreeCamera::Move` com teste de colisão (`camera.cpp`), `AppendSceneryCollisionBoxes`
(`scenery.cpp`), `CollectFreeCameraSolids`/`BuildingCollisionBox` (`main.cpp`); testes em
`logic_tests` e o E2E `free_camera_collision`; o E2E `free_camera` sobe antes de voar (o jogador
agora é sólido para a câmera).

---

## 2026-12-05 — Personagem novo em estilo cartoon

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> a minha tarefa seria de trocar a aparencia do personagem, que esta num estilo meio minecraft, para
> um estilo mais fiel ao Subway Surfers.

(A IA explicou que não pode copiar personagens, modelos ou texturas do Subway Surfers e propôs um
personagem **original** no mesmo estilo cartoon, gerado por código ou a partir de um modelo CC0.
Resposta: "caminho 1, por favor." = gerar por código em `tools/gen_models.py`.)

**Gerado:** `model_player()` em `tools/gen_models.py` gera `data/procedural/player.obj` (personagem
original: cabeça grande, boné azul-petróleo e verde-limão, olhos grandes, fone de ouvido, moletom laranja com
bolso canguru e cordões, mochila azul-petróleo, jeans com barra dobrada e tênis verde-limão), com as
mesmas 6 partes que `DrawPlayer()` anima (`torso`, `head`, `leg-left/right`, `arm-left/right`; topo
da AABB de braços/pernas = ombro/quadril) e 6 cores novas no atlas. `main.cpp` carrega o modelo novo
com a textura `atlas.png`; o Kenney Blocky Characters foi removido (`data/FONTES.txt` atualizado).
Novo cenário E2E `player_model` (câmera livre de frente, 3/4, lado e costas).

Ajuste pedido em seguida, antes do commit:

> Quero que o personagem utilize um bone

**Gerado:** boné virado para a frente (copa azul-petróleo, aba e botão verde-limão, emblema redondo;
`cap_dome()` e `player_head()` em `tools/gen_models.py`); as mechas espetadas e o arco do fone saem, o
cabelo aparece nas laterais e na nuca, olhos e sobrancelhas descem um pouco para caber sob a aba.

Segundo ajuste, antes do commit:

> ok, eu acho ainda que a esta meio estranho a textura da  cabeca do personagem vendo de costas. realize
> ajustes para melhorar este quesito.

**Gerado:** o cabelo vira uma camada justa à cabeça só atrás e dos lados (`partial_ellipsoid()`, com a
linha da nuca em curva, `hair_line()`), no lugar das esferas soltas e mechas; o boné (`player_cap()`)
é inclinado para trás para cobrir a nuca e ganha, atrás, a abertura com a tira de regulagem e a fivela.
Nova pose `back_head` (costas, na altura da cabeça) no E2E `player_model`.

---

## 2026-12-05 — Cambalhota no rolamento

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> Ok. Nossa proxima tarefa é corrigir a animacao do boneco. Queremos que o personagem faca uma animacao de
> rolagem.

**Gerado:** a perna do personagem vira coxa + canela (`player_thigh()`/`player_shin()` em
`tools/gen_models.py`, objetos `shin-left`/`shin-right`), e `DrawPlayer()` (`main.cpp`) ganha uma
hierarquia de 2 níveis (canela filha da coxa, joelho dobrando na corrida e no pulo) e a cabeça como parte
articulada. O rolamento deixa de achatar o modelo e vira uma cambalhota: o corpo se encolhe, gira 360° para
a frente em torno do eixo lateral e estica de volta (`ROLL_*`, `TUCK_POSE`); a colisão não muda. Novo E2E
`roll_animation` (5 fotos de lado durante o rolamento).

Ajuste pedido em seguida, antes do commit:

> Ok. Ficou legal a animacão, mas se torna nitido que o personagem encolhe durante o rolamento, realize os
> ajustes necessarios para corrigir

**Gerado:** sai a escala de 68% da pose encolhida; no lugar, uma pose mais fechada (queixo no peito,
coxas e joelhos mais dobrados, braços à frente das pernas) cujo raio, calculado sobre os vértices do
modelo, é ~0.54 m (`ROLL_RADIUS`), de modo que a "bola" do tamanho real passa sob a barreira alta. O E2E
`roll_animation` põe uma barreira alta no meio da cambalhota, fotografa de frente e confere que o
jogador passa sem morrer.

---

## 2026-12-05 — Corrida com a animação da KayKit

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompts:**

> o que voce acha de utilizar as animacoes deste site: https://kaylousberg.itch.io/kaykit-character-animations,
> quero apenas sua opinião e se eh factivel

> e como seria o processo de usar somente a animacao de corrida?

> Pode comecar, o pacote esta baixado em C:\Users\Hérica\Downloads\KayKit_Character_Animations_1.1

(A IA propôs não colocar animação esquelética no jogo: extrair os ângulos da corrida uma vez, fora do
jogo, e aplicá-los às partes rígidas do personagem.)

**Gerado:** `tools/extract_run_cycle.py` (só biblioteca padrão) lê `Rig_Medium_MovementBasic.glb`
(KayKit Character Animations 1.1, CC0, copiado sem modificação para `data/kaykit/character-animations/`
com a licença), calcula a pose global dos ossos na animação "Running_A" e converte para rotações
relativas às nossas partes (membros pela direção do osso, tronco e cabeça pela rotação em relação ao
repouso; braços fechados para o nosso tronco estreito), gravando `data/kaykit/run_cycle.txt`.
`include/animation.h`/`src/animation.cpp` (`RunCycle`, sem GL, com testes em `logic_tests`) carregam e
interpolam a tabela; `DrawPlayer()` passa a usá-la na corrida, com rotações em 3 eixos e o tronco girando
no quadril. O braço do personagem vira braço + antebraço (cotovelo) em `tools/gen_models.py`. Novo E2E
`run_animation` (4 fotos de lado ao longo do ciclo). `data/FONTES.txt` e `CLAUDE.md` atualizados.

Ajustes pedidos em seguida, antes do commit:

> eu acho que tem um espaco vazio  muito grande entre os bracos e o tronco. quero que corrija isto

> eu acho que tem um espaco vazio  muito grande entre os ombros do personagem e o tronco. quero que corrija isto

**Gerado:** em `tools/extract_run_cycle.py` os braços fecham mais (`ARM_CLOSE` = 0.85, `FOREARM_OPEN` =
0.1, valores conferidos testando os vértices do braço contra a superfície do tronco, sem atravessá-lo) e
`data/kaykit/run_cycle.txt` foi regerado; em `tools/gen_models.py` (`player_torso`) o moletom ganha uma
faixa larga no alto, que chega até a esfera do ombro de cada braço, e as alças da mochila sobem junto.

---

## 2026-12-06 — Pulo com a animação da KayKit

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompts:**

> Seguindo a mesma logica, quais outras animacoes do kit podemos aproveitar?

(A IA listou os clipes do pacote e sugeriu, em ordem: pulo, troca de faixa, game over e menu.)

> Ok, faremos por partes, comece pelo item 1.

**Gerado:** `tools/extract_run_cycle.py` passa a extrair também o pulo: trechos de "Jump_Start" (impulso,
sem o agachamento de antes, porque o pulo do jogo sai na hora da tecla), "Jump_Idle" (voo) e "Jump_Land"
(pernas descendo e amortecimento) viram `data/kaykit/jump_air.txt` e `data/kaykit/jump_land.txt`
(`run_cycle.txt` sai idêntico). Em `animation.h/.cpp`: `RunCycle::SampleClamped` (trecho não cíclico),
`MixAngles` (mistura pelo caminho angular mais curto), `JumpAirPhase` e `JumpAnim` (fase do voo pela
velocidade vertical, com avanço limitado, e tempo desde o pouso), com testes em `logic_tests`. `DrawPlayer()`
usa o voo no ar e o amortecimento depois do pouso, com o pé mais baixo preso à base da caixa de colisão e
misturas curtas com a corrida. Novo E2E `jump_animation` (6 fotos de lado ao longo do pulo, com uma barreira
baixa sob o topo). `CLAUDE.md` e `data/FONTES.txt` atualizados.

---

## 2026-12-06 — Troca de faixa com a animação da KayKit

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> Commit and begin item 2

(Item 2 da lista anterior: usar "Dodge_Left"/"Dodge_Right" da KayKit na troca de faixa.)

**Gerado:** `Rig_Medium_MovementAdvanced.glb` (KayKit, CC0, sem modificação) copiado para
`data/kaykit/character-animations/`; `tools/extract_run_cycle.py` extrai o trecho 0–0.2 s de cada desvio
(agacha, inclina e tomba para o lado) para `data/kaykit/dodge_left.txt` e `dodge_right.txt` (as outras
tabelas saem idênticas). `LaneAnim` (`animation.h/.cpp`, com teste em `logic_tests`) dá uma inclinação em
[-1, 1] que vai ao lado do movimento com velocidade limitada e volta a 0 depois da troca; `DrawPlayer()`
amostra o desvio do lado certo nessa intensidade e mistura com a corrida (no ar, só o tronco e a cabeça).
Novo E2E `lane_dodge` (4 fotos de frente). `CLAUDE.md` e `data/FONTES.txt` atualizados.

---

## 2026-12-06 — Queda no game over com a animação da KayKit

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> Do item 3 first.

(Item 3 da lista anterior: animação de game over com "Hit"/"Death" da KayKit; a troca de faixa do item 2
ainda não estava commitada.)

**Gerado:** `Rig_Medium_General.glb` (KayKit, CC0, sem modificação) copiado para
`data/kaykit/character-animations/`; `tools/extract_run_cycle.py` extrai "Death_A" (0–0.6 s: jogado para trás,
cai de costas) para `data/kaykit/death.txt`, com uma coluna a mais por quadro, o deslocamento do quadril para
baixo e para trás (`clip N P dz`; o parser de `animation.cpp` aceita a coluna opcional, com teste em
`logic_tests`). `DrawPlayer()` mostra a queda em GAME_OVER (`g_DeathTime`), saindo da pose em que estava;
morto no ar, o desenho cai até o chão, e o corpo deitado nunca entra no chão. A janela de fim de jogo foi para o
alto da tela, para a queda ficar visível embaixo dela. Novo E2E `death_animation` (bate num trem no ar).
`CLAUDE.md` e `data/FONTES.txt` atualizados.

---

## 2026-12-07 — Sombras do sol e luz indireta

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> precisamos melhorar a iluminacao, adicionar mais sombras e luz mais indireta tambem, ajusta isso pra mim e comita na main direto

**Gerado:** shadow mapping do sol (`CreateShadowMap`, `ComputeSunShadowMatrices` e passe de profundidade em
`main.cpp`, com `Matrix_Orthographic`/`Matrix_Camera_View`; `SunShadow` com PCF de 12 amostras no bloco
duplicado dos shaders) e luz indireta aproximada em `BlinnPhong` (ambiente em hemisfério céu/chão,
preenchimento do céu, oclusão de contato e na sombra); sol mais baixo, postes mais fracos; cenário E2E
`shadows`; `CLAUDE.md` atualizado.

---

## 2026-12-07 — Animação esquelética, Tarefa 1: matemática do esqueleto

**Ferramenta:** Claude Code (Claude Opus 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 1 do plano `animacao-esqueletica` (matemática do esqueleto, sem GL), copiado
em `docs/prompts/animacao-esqueletica-task-1.md`.

**Gerado:** `include/skeleton.h` e `src/skeleton.cpp` (quatérnio, slerp, T·R·S, pose, amostragem de clipes,
mistura de poses, matrizes globais e de pele, giro de junta no espaço do modelo), registrados em
`CMakeLists.txt` (`SOURCES` e `logic_tests`) e `Makefile.macOS`; testes `Test_QuatToMatrixMatchesAxisAngle`,
`Test_SlerpShortestPathAndEnds`, `Test_SampleClipInterpolatesAndClamps`,
`Test_GlobalAndSkinMatricesOfChain`, `Test_BlendPoses` e `Test_RotateJointInModelSpace` em
`tests/logic_tests.cpp`.

---

## 2026-12-07 — Animação esquelética, Tarefa 2: leitor de glTF (cgltf) e assets

**Ferramenta:** Claude Code (Claude Opus 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 2 do plano `animacao-esqueletica` (leitor de glTF com cgltf, assets KayKit
Protagonists), copiado em `docs/prompts/animacao-esqueletica-task-2.md`.

**Gerado:** `include/gltf_character.h` e `src/gltf_character.cpp` (`LoadSkinnedCharacter`: malha com pesos e
esqueleto reordenado com o pai antes do filho; `LoadClips`: clipes por nome, ligados às juntas por nome),
`src/cgltf.cpp` (implementação do cgltf), `third_party/cgltf/cgltf.h` (cgltf v1.15, MIT, vendorizado),
assets `data/kaykit/protagonists/` (Protagonist_A/B.glb, textura, License.txt, sem modificação),
registro em `CMakeLists.txt` (`SOURCES`, `logic_tests` e `-I`), `Makefile.macOS` e `data/FONTES.txt`; testes
`Test_LoadProtagonistB`, `Test_LoadProtagonistA` e `Test_LoadPlayerClips` em `tests/logic_tests.cpp`.

---

## 2026-12-07 — Animação esquelética, Tarefa 3: pose do jogador (sem GL)

**Ferramenta:** Claude Code (Claude Opus 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 3 do plano `animacao-esqueletica` (pose do jogador por esqueleto: corrida, pulo,
pouso, desvio, cambalhota e morte), mais a decisão da dupla depois do primeiro relatório (a cabeça com o boné
não cabia na caixa de colisão nem na bola da cambalhota com 1.8 m de altura: **desenhar os personagens menores,
`PLAYER_DRAW_HEIGHT`, e manter a caixa perto do tamanho de hoje**), copiados em
`docs/prompts/animacao-esqueletica-task-3.md`.

**Gerado:** `include/player_pose.h` e `src/player_pose.cpp` (`PlayerClips`, `LoadPlayerClips`,
`ComputePlayerPose`, `PlayerModelScale`, constantes de pulo/pouso/morte/cambalhota, `PLAYER_DRAW_HEIGHT` = 1.26 m
e `PLAYER_DRAW_CENTER_Z`), registrados em `CMakeLists.txt` (`SOURCES` e `logic_tests`) e `Makefile.macOS`;
`include/game_config.h` (`PLAYER_HALF_WIDTH` 0.42 e `PLAYER_HALF_DEPTH` 0.45, medidos no guri); testes
`Test_PlayerPoseContinuous`, `Test_PlayerFitsCollisionBox`, `Test_RollBallRadius` e `Test_FeetNotBelowGround`
e a faixa de `Test_PlayerBoxMatchesModel` atualizada em `tests/logic_tests.cpp`.

---

## 2026-12-07 — Animação esquelética, Tarefa 4: skinning na GPU e troca do personagem no jogo

**Ferramenta:** Claude Code (Claude Opus 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 4 do plano `animacao-esqueletica` (skinning no vertex shader, personagens
Protagonists da KayKit no lugar do personagem de partes rígidas, remoção do que ficou sem uso) e as decisões
do coordenador (pose calculada uma vez por quadro e usada também no passe de sombra, contrato do desenho igual
ao de `PoseVerticesMeters`, constantes duplicadas apagadas do `main.cpp`, cache por personagem, morte no meio
do rolamento), copiados em `docs/prompts/animacao-esqueletica-task-4.md`.

**Gerado:** `src/shader_vertex.glsl` (atributos `bone_ids`/`bone_weights`, uniforms `skinned` e
`bone_matrices[MAX_BONES]`), `src/main.cpp` (`PlayerCharacter`, `g_Characters[2]`, `g_PlayerCharacter`,
`LoadPlayerCharacter`, `ComputePlayerFrame`, novo `DrawPlayer`, `g_Tex.player`, `MAX_BONES` injetado por
`LoadShader`, `skinned = 0` em `DrawObject`/`DrawDynamicStripMesh`), `src/player_pose.cpp` (cache dos pés por
malha; morte no meio da cambalhota sem afundar no chão), `include/animation.h`/`src/animation.cpp` (sem
`RunCycle`/`MixAngles`/`JointAngles`), `tests/logic_tests.cpp` (testes antigos removidos; caso "morte rolando"
em `Test_FeetNotBelowGround`), `tools/gen_models.py` (sem `model_player`), `data/FONTES.txt`, comentário em
`src/autotest.cpp`; apagados `data/procedural/player.obj`, as seis tabelas `data/kaykit/*.txt` e
`tools/extract_run_cycle.py`.

## 2026-12-07 — Animação esquelética, Tarefa 5: escolha entre o guri e a guria no menu

**Ferramenta:** Claude Code (Claude Sonnet 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 5 do plano `animacao-esqueletica` (botão "Personagem: Guri/Guria" no menu,
`SelectPlayerCharacter` com a animação zerada, cenário E2E `character_select`) e as decisões do coordenador
(estado de animação e cache da pose zerados/refeitos na troca), copiados em
`docs/prompts/animacao-esqueletica-task-5.md`.

**Gerado:** `src/main.cpp` (`SelectPlayerCharacter`, botão no `Gui_Menu`), `src/autotest.cpp` (cenário
`character_select`).

Rodada de correção (decisão do controlador, em `docs/prompts/animacao-esqueletica-task-5.md`): janela do menu
à esquerda, câmera "vitrine" à frente do jogador no MENU e personagem correndo no lugar; E2E sujando o estado
de animação antes da troca. **Gerado:** `src/main.cpp` (`MenuShowcasePose`, `GuiBeginLeft`, passada no MENU),
`src/autotest.cpp` (`Hook_CharacterSelect`).

## 2026-12-07 — Animação esquelética, Tarefa 6: documentação e verificação final

**Ferramenta:** Claude Code (Claude Sonnet 5.5), subagente por tarefa

**Prompt:** brief da Tarefa 6 do plano `animacao-esqueletica` (atualizar `CLAUDE.md` e o plano para a animação
esquelética dos Protagonists e rodar a verificação final) e as decisões do coordenador (verificação só no macOS,
sem push nem PR, fatos e limitações a documentar, menções obsoletas a remover), copiados em
`docs/prompts/animacao-esqueletica-task-6.md`.

**Gerado:** `CLAUDE.md` (requisitos, mapa de módulos, pipeline do personagem com esqueleto, contrato C++ ↔ GLSL
com as locations 3/4, `skinned`, `bone_matrices` e `MAX_BONES`, caixa de colisão, assets, GUI, controles, cenário
`character_select`, limitações, áreas não editadas), `docs/PLANO-IMPLEMENTACAO.md` (Tarefa 7.4). Não toca em
`README.md` nem em `SPEC.md`.

## 2026-12-07 — Animação esquelética: ajustes finais da revisão

**Ferramenta:** Claude Code (Claude Sonnet 5.5)

**Prompt:** quatro ajustes pequenos da revisão final (valor genérico inteiro padrão para o atributo 3
`bone_ids`, comentário sobre o limite de `MAX_BONES`, comentário de que o ajuste ao chão em `player_pose.cpp` é
só visual, exemplo de nome de objeto do `CLAUDE.md`), copiado em `docs/prompts/animacao-esqueletica-final-fixes.md`.

**Gerado:** `src/main.cpp`, `src/player_pose.cpp`, `CLAUDE.md`.

## 2026-12-07 — Apresentação final: deck, cenários de demo ao vivo e roteiros

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:** pedido em 4 partes (levantamento dos requisitos para a apresentação, deck de slides com screenshots
reais, cenários de demo ao vivo com uma flag `--demo` e um script, roteiro de fala em duas versões) e a
resposta da dupla à proposta, copiados em `docs/prompts/apresentacao-final.md`.

**Gerado:** `include/autotest.h`, `src/autotest.cpp` (modo `--demo`/`--demo-list`, campo `end_pause`,
`DodgeBarrierAhead` extraído do piloto da `marathon`, cenários `demo_menu`, `demo_curve_tunnel`,
`demo_free_camera`, `demo_ramp_roof`, `demo_powerups_pig`, `demo_death`), `src/main.cpp` (dt fixo só no
`--autotest`, janela maximizada na demo, foco ignorado durante o roteiro), `tests/run_demo.sh`,
`docs/apresentacao/roteiro-completo.md`, `docs/apresentacao/roteiro-topicos.md`, `CLAUDE.md`. O deck é um
artifact fora do repositório. Não toca em `README.md` nem em `SPEC.md`; a análise crítica do uso de IA ficou
como lacuna para a dupla.

## 2026-12-07 — Bug: câmera atravessa o trem da faixa do meio no túnel

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:** "preciso ajustar um bug, quando estamos num tunel, e tem trem na faixa do meio, a camera atravessa o
trem e ve por dentro dele"

**Gerado:** `include/camera.h`, `src/camera.cpp` (`CameraLateralClearOf`, constantes `CAMERA_SOLID_*`, parâmetro
`solids` em `Snap`/`Update`, acessor `Lateral()`), `src/main.cpp` (`CameraObstacleSolids()`), `src/autotest.cpp`
(cenário `tunnel_train_camera`), `tests/logic_tests.cpp` (`Test_CameraAvoidsTrainInTunnel`), `CLAUDE.md`.

## 2026-12-07 — Bug: prédios fora do túnel escurecem com a câmera dentro dele

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:** "vamos arrumar um bug de iluminacao agora, quando entro no tunnel, a cena fica escura, isso ta correto o
problema é que os predios do fundo ficam escuros tambem que nao deveria, analisa e corrige"

**Gerado:** `src/main.cpp` (o escurecimento do túnel passa dos uniforms globais de sol/ambiente para
`tunnel_shape.w`, que só vale dentro do túnel), `include/scenery.h` (remove `TUNNEL_SUN_FACTOR`), `CLAUDE.md`.

## 2026-12-07 — Sol e nuvens no céu

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompts:**

> adiciona um sol pra nao ficar um céu vazio

> adiciona nuvens tb

**Gerado:** céu desenhado (`DrawSky` em `main.cpp`: quad perpendicular à visão, antes dos opacos, sem z-buffer,
`object_id == SUN`) com gradiente horizonte → zênite, sol (disco + halo no azimute de `SUN_DIRECTION`, a ~13° de
elevação para entrar no quadro) e nuvens procedurais (fbm de ruído de valor projetado num plano) em `SkyColor()` do
fragment shader, usada também pela névoa; uniforms `sun_disc_direction`, `sun_disc_params`, `sky_zenith_color`;
cenário E2E `sky_sun`; `CLAUDE.md` atualizado.

## 2026-12-07 — Mais prédios, fundo da largada e rodovia sobre os túneis

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompts:**

> adiciona mais predios e ambiente pra nao aparecer o descampado pro usuario
> no comeco na parte de tras tambem coloca algo pra melhorar o ambiente

> adiciona rodovias por cima dos tuneis com continuacao da ponte

**Gerado:** `AppendBackdropBuildings` (`scenery.cpp`): duas fileiras de prédios atrás da da frente (x = ±17.5 e
±27 m, maiores, rareadas no lado de dentro das curvas) e uma fileira atravessada atrás da largada (fundo da vitrine
do menu); `BuildingInstance.scale`/`faces_forward`; viaduto procedural (`model_overpass` em `tools/gen_models.py`,
`data/procedural/overpass.obj`: tabuleiro com asfalto, faixas pintadas, muretas e pilares) desenhado no meio de
cada túnel por `ComputeOverpasses`/`DrawOverpass`, com colisão da câmera livre; cenário E2E `overpass`;
`FREE_CAMERA_TRACK_REACH` 30 → 33.5 m; `CLAUDE.md` atualizado.

## 2026-12-07 — E2E imune a teclado e mouse reais

**Ferramenta:** Claude Code (Claude Opus 5.5)

**Prompt:**

> arruma os e2e

**Gerado:** na bateria completa, `game_over`, `roof_hop` e `ramp_side_block` falhavam só quando alguém digitava
em outra janela (cada cenário abre uma janela que roubava o foco e recebia as teclas); isolados passavam. No
`--autotest` a janela agora abre sem foco (`GLFW_FOCUSED`/`GLFW_FOCUS_ON_SHOW` desligados) e `KeyCallback()`
(depois do `Correcao_KeyCallback`) e `CursorPosCallback()` ignoram a entrada real; o roteiro continua injetando
por `HandleKey()`/`FreeCameraMouseLook()`. `CLAUDE.md` atualizado.
