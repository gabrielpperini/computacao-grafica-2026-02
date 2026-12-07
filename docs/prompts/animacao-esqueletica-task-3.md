### Task 3: Pose do jogador (sem GL)

**Files:**
- Create: `include/player_pose.h`, `src/player_pose.cpp`
- Modify: `CMakeLists.txt`, `Makefile.macOS`, `include/game_config.h` (`PLAYER_HALF_WIDTH`/`PLAYER_HALF_DEPTH`, com o valor medido no Step 4)
- Test: `tests/logic_tests.cpp`

**Interfaces:**
- Consumes: Tarefas 1 e 2; `JumpAnim`, `JUMP_LAND_TIME`, `DEATH_DURATION`, `DEATH_BLEND_TIME`, `JUMP_TAKEOFF_BLEND`, `ROLL_*` (as que existem hoje em `main.cpp` vão para `player_pose.h`)
- Produces:
  - `struct PlayerClips { AnimationClip run, jump_start, jump_idle, jump_land, dodge_left, dodge_right, death; };`
  - `bool LoadPlayerClips(const std::string& data_dir, const Skeleton& s, PlayerClips* out, std::string* error);`
  - `struct PlayerPoseInput { bool grounded; float run_phase; JumpAnim jump; float lean; float roll_phase; bool dead; float death_time; };` (`roll_phase < 0` = não está rolando; senão 0..1)
  - `struct PlayerPoseOutput { Pose pose; float lift; float spin; glm::vec3 spin_center; };` (`lift` e `spin_center` em unidades do modelo; `spin` em rad em torno de X do modelo)
  - `void ComputePlayerPose(const Skeleton& s, const PlayerClips& c, const PlayerPoseInput& in, PlayerPoseOutput* out);`
  - `float PlayerModelScale(const SkinnedMeshData& m);` (= `PLAYER_HEIGHT / (bbox_max.y - bbox_min.y)`)
- A ordem das camadas é a do `DrawPlayer()` de hoje: corrida, depois voo ou pouso, depois desvio (no chão o corpo todo; no ar só `spine`, `chest` e `head` via `BlendJoints`), depois cambalhota (`tuck`), depois morte. No voo, no pouso e no desvio, `lift` põe o mais baixo entre `foot.*`/`toes.*` na altura de repouso desses ossos. Na morte, `lift ≥` o necessário para nenhuma junta ficar abaixo de y = 0.

- [ ] **Step 1: Escrever os testes que falham.** Todos rodam para **os dois personagens** (carregam o `.glb` e os clipes de cada um), posam a malha na CPU (soma ponderada de `SkinMatrices` por vértice, a mesma conta do shader) e convertem para metros com `PlayerModelScale`.

```cpp
static void Test_PlayerPoseContinuous() {
    // roteiro com dt = 1/60: 1 s correndo; pula (JumpAnim::Step como no jogo); lean vai a -1 no meio do voo;
    // pousa; rola (roll_phase 0→1 em ROLL_DURATION); morre no ar (dead, death_time cresce)
    // em cada passo: nenhum vértice posado anda mais que 0.12 m em relação ao passo anterior
}
static void Test_PlayerFitsCollisionBox() {
    // corrida (64 fases) e desvio (lean ±1) no chão, só os vértices cujo osso de maior peso é
    // hips, spine, chest ou head (tronco, cabeça com boné, mochila):
    // |x| <= PLAYER_HALF_WIDTH + 0.03 e |z| <= PLAYER_HALF_DEPTH + 0.03 (em metros, centrado como no desenho)
}
static void Test_RollBallRadius() {
    // roll_phase entre ROLL_TUCK_IN e ROLL_TUCK_OUT: todo vértice a <= 0.54 m de spin_center
    // e o ponto mais alto da bola a <= 1.08 m do chão
}
static void Test_FeetNotBelowGround() {
    // pouso (land_time 0..JUMP_LAND_TIME), desvio no chão e morte (death_time 0..2 s):
    // y mínimo dos vértices posados >= -0.02 m
}
```

- [ ] **Step 2: Rodar e ver falhar.** Expected: erro de compilação.
- [ ] **Step 3: Implementar `ComputePlayerPose`.** Tuck = `Jump_Start` em 0.25 s, mais `RotateJointInModelSpace` em torno do X do modelo com as constantes `TUCK_THIGH`, `TUCK_SHIN`, `TUCK_ARM`, `TUCK_SPINE`, `TUCK_HEAD` (rad). Ajustar essas constantes e `ROLL_CENTER_*` até `Test_RollBallRadius` passar. Se não houver pose que caiba em 0.54 m, por causa do boné e da mochila, parar e perguntar.
- [ ] **Step 4:** Rodar `Test_PlayerFitsCollisionBox` imprimindo o |x| e o |z| máximos de cada personagem. Pôr em `game_config.h` o maior dos dois arredondados para cima em 1 cm (**se |z| > 0.45 m, parar e perguntar**), atualizar o comentário da caixa e rodar **todos** os `logic_tests` (a colisão depende da caixa). Expected: `OK`.
- [ ] **Step 5: Commit** `IA: pose do jogador por esqueleto (corrida, pulo, desvio, cambalhota, morte)`.

---


---

### Decisão da dupla e instruções do coordenador (depois do primeiro relatório, que parou nas duas condições de parada: meia-profundidade medida > 0.45 m e bola da cambalhota > 0.54 m por causa da cabeça com o boné)

The user decided: draw the characters smaller, keep the collision box about today's size. Resume Task 3 with these rulings (all binding):

1. Draw height: add `PLAYER_DRAW_HEIGHT` (in player_pose.h, same value for both characters). `PlayerModelScale(mesh)` = PLAYER_DRAW_HEIGHT / model height. PLAYER_HEIGHT (1.8, collision box height) stays unchanged. Choose PLAYER_DRAW_HEIGHT as the LARGEST value (2 decimal places) for which the guri (B) satisfies BOTH: trunk+head+backpack fit with half-depth |z| <= 0.45 m, and the roll ball radius <= 0.54 m with top <= 1.08 m. Expected around 1.3 m. Report the value and the margin.
2. Box centering: you may shift the drawn model along z (a draw offset in model units, output in PlayerPoseOutput or a constant) so that B's trunk extents are centered on the box — use the "best center" you measured. PLAYER_HALF_WIDTH/PLAYER_HALF_DEPTH = B's measured values at that height, rounded up 1 cm (must be <= 0.45 depth).
3. Guria (A) is drawn at the same PLAYER_DRAW_HEIGHT. In Test_PlayerFitsCollisionBox, for A check only |x| and the FRONT (+z) extent; the overhang behind (hair bun) is an accepted, documented limitation — print A's back overhang in the report. Roll test runs for both; if A's ball does not fit at that height, report the number (don't shrink further) and assert it only for B, with a comment.
4. Test_PlayerPoseContinuous: replace the absolute 0.12 m limit with pop detection — for each step of the scripted sequence, the max vertex displacement must be <= 2.5 × max(previous step, next step) + 0.02 m (so smooth fast motion passes, a sudden jump fails). Keep the scripted transitions (run→jump→lean mid-air→land→roll→death in air).
5. Feet: compute `lift` from the minimum y of the posed mesh vertices weighted to foot/toes joints (CPU skinning of that subset), not from joint positions. Change ComputePlayerPose to take `const SkinnedMeshData& mesh` (it contains the skeleton) instead of `const Skeleton&`. Death: lift so no posed vertex goes below y = 0 (-0.02 tolerance as in the test).
6. Your two choices (blending across jump-clip seams; dropping the dodge's sideways hip motion) are accepted.

Then finish per the brief: all logic_tests OK, make -f Makefile.macOS clean, commit (IA: prefix, docs/prompts copy, PROMPTS.md entry mentioning the user decision), append to your report file, and reply with the short status contract.

---

### Correção do coordenador (depois do segundo relatório)

Controller ruling on your first concern: a head entering an obstacle before death is a visible collision bug, so the guria's front must fit. Make the draw center in z per character: keep PLAYER_DRAW_CENTER_Z for the guri; for the guria compute/define her own center so her FRONT (+z) extent, running and dodging, is <= PLAYER_HALF_DEPTH (all overhang goes behind — the user accepted the bun overhanging behind). Expose it so Task 4 can use it per character (e.g. a function `float PlayerDrawCenterZ(int character)` or a field computed from the mesh — your call, keep it simple, and document the interface in player_pose.h). Restore the guria's fit test to assert |x| and front; print her back overhang. Her roll ball (0.587) stays asserted only for the guri — documented limitation. Re-run the covering tests (full logic_tests), commit (IA: prefix), append a fix report to your report file, and reply with the short status contract.
