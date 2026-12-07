### Task 4: Skinning na GPU e troca do personagem no jogo

**Files:**
- Modify: `src/shader_vertex.glsl`, `src/main.cpp` (`LoadShader` define `MAX_BONES`; uniforms; VAO do personagem; `DrawPlayer()`; `DrawObject()`/`DrawDynamicStripMesh()` enviam `skinned = 0`; carregamento; `g_Tex.player` = `protagonist_texture.png`), `src/autotest.cpp` (cenários do jogador que citam partes)
- Delete: `data/procedural/player.obj`, `data/kaykit/*.txt`, `tools/extract_run_cycle.py`, `RunCycle`/`MixAngles`/`JointAngles` em `animation.h/.cpp` e os testes deles, `model_player()` e os `player_*` de `tools/gen_models.py` (rodar o script depois e conferir que os outros OBJ e o `atlas.png` não mudam)

**Interfaces:**
- Consumes: Tarefas 1–3
- Produces (contrato C++ ↔ GLSL):
  - `layout(location = 3) in uvec4 bone_ids;` (`glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE, ...)`) e `layout(location = 4) in vec4 bone_weights;`
  - `uniform int skinned; uniform mat4 bone_matrices[MAX_BONES];`, com `const int MAX_BONES = 32;` em `main.cpp`, injetado por `LoadShader()`
  - No shader: com `skinned != 0`, `S = Σ wᵢ·bone_matrices[idᵢ]`; posição `S·p` e normal `normalize(mat3(S)·n)` antes de `model`. Os blocos `BlinnPhong()` duplicados ficam intactos.
  - `struct PlayerCharacter { SkinnedMeshData mesh; PlayerClips clips; GLuint vao; GLsizei index_count; float scale; };` e `PlayerCharacter g_Characters[2];` (índice 0 = guri, `Protagonist_B`; 1 = guria, `Protagonist_A`) e `int g_PlayerCharacter = 0;`. Nesta tarefa, `DrawPlayer()` usa sempre `g_Characters[g_PlayerCharacter]`. A escolha no menu é a Tarefa 5.
  - `DrawPlayer()`: `model = TrackPlacement(frame, x, body_y, PLAYER_MODEL_YAW) * RotateXAbout(..., spin_center·k, spin) * Matrix_Scale(k, k, k) * Matrix_Translate(-cx, lift, -cz)`, textura `g_Tex.player`, `object_id PLAYER`, `UV_OBJ`.

- [ ] **Step 1:** Implementar shader, uniforms, VAO (`GL_STATIC_DRAW`) e o novo `DrawPlayer()`. Remover o que está em "Delete".
- [ ] **Step 2:** Compilar sem warnings: `make -f Makefile.macOS` e `cmake --build build`. Expected: zero warnings do nosso código. `grep -rn "glm::rotate\|glm::scale\|glm::translate" src include/skeleton.h include/player_pose.h include/gltf_character.h` não acha nada.
- [ ] **Step 3:** Rodar `logic_tests`. Expected: `OK`.
- [ ] **Step 4:** Rodar os E2E do jogador e conferir as fotos com Read: `run_animation`, `jump_animation`, `lane_dodge`, `death_animation`, `roll_animation`, `player_model`, `showcase`, `ramp_train`, `roof_hop`, `moving_train_hit`, `game_over_gui`. Expected: todos `OK`. Nas fotos: o garoto de boné laranja virado para trás aparece com a textura certa, nada está esticado, os outros objetos estão iguais aos de antes e a bola passa sob a barreira.
- [ ] **Step 5:** Rodar `bash tests/run_e2e.sh` inteiro. Expected: todos `OK`. O `perf_heavy` continua abaixo de 16 ms.
- [ ] **Step 6: Commit** `IA: personagens Protagonists da KayKit animados por esqueleto (skinning na GPU)`.

---


### Decisões do coordenador (vinculantes; o brief é anterior a algumas)

1. O `main.cpp` define as constantes que a Tarefa 3 levou para `player_pose.h` (DEATH_*, JUMP_LAND_*, JUMP_TAKEOFF_BLEND, ROLL_* etc.). Incluir `player_pose.h` no `main.cpp` e APAGAR as cópias do `main.cpp`.
2. O desenho usa a altura e o centro de desenho por personagem: model = TrackPlacement(frame, x, body_y, PLAYER_MODEL_YAW) * [rotação em X de spin em torno de spin_center] * Matrix_Scale(k,k,k) * Matrix_Translate(0, lift, -PlayerDrawCenterZ(personagem)) — igual a `PoseVerticesMeters` (spin_center.z recebe o mesmo deslocamento do centro de desenho). k = PlayerModelScale(malha) (usa PLAYER_DRAW_HEIGHT, não PLAYER_HEIGHT). Só os helpers Matrix_* de matrices.h.
3. Shadow mapping (commit 2d025cd): DrawPlayer() é chamado também no passe de sombra (mesmo programa, uniform shadow_pass). O skinning no vertex shader vale para os dois passes. Calcular a pose (ComputePlayerPose + GlobalMatrices + SkinMatrices) UMA vez por quadro e reutilizar nas duas chamadas. A sombra do jogador precisa acompanhar a animação.
4. Cache por personagem: ComputePlayerPose varre a malha a cada chamada (lista de vértices dos pés, re-skin da pose de repouso, pose encolhida). Se isso pesar no quadro, acrescentar um cache por personagem dentro de player_pose (mantendo os testes). No mínimo o perf_heavy continua abaixo do limite.
5. Apagar só as seis tabelas do topo de data/kaykit/ (run_cycle, jump_air, jump_land, dodge_left, dodge_right, death .txt); os License.txt das subpastas ficam. Tirar model_player()/player_* de tools/gen_models.py: rodar `python3 tools/gen_models.py` depois e conferir que nenhum outro arquivo gerado mudou (se o atlas.png mudar só porque as células do personagem sumiram, manter as células para não mexer nele).
6. Textures: acrescentar `GLuint player;` carregada de data/kaykit/protagonists/protagonist_texture.png.
7. `struct PlayerCharacter { SkinnedMeshData mesh; PlayerClips clips; GLuint vao; GLsizei index_count; float scale; };`, `PlayerCharacter g_Characters[2];` (0 = Protagonist_B guri, 1 = Protagonist_A guria — clipes carregados por personagem, a ordem das juntas difere), `int g_PlayerCharacter = 0;`. DrawPlayer usa g_Characters[g_PlayerCharacter]. Sem botão no menu ainda (Tarefa 5).
8. Pendência conhecida (só corrigir se for simples): morrer no meio do rolamento — o limite da morte ignora o giro. Se a bola afundar no chão, corrigir em player_pose e acrescentar o caso a Test_FeetNotBelowGround.
9. E2E neste Mac: `make -f Makefile.macOS`, `E2E_BIN_DIR=bin/macOS bash tests/run_e2e.sh <cenario>`; fotos em bin/macOS/e2e/*.png — abrir com Read e olhar de verdade. Cenários que citam as partes antigas ou as texturas antigas: atualizar o mínimo. A caixa de colisão agora é 0.42×0.45 (Tarefa 3): se um E2E de jogo falhar por isso, corrigir a expectativa só se ela calcula a partir das constantes de forma errada; regressão real de jogo deve ser relatada, não mascarada.
