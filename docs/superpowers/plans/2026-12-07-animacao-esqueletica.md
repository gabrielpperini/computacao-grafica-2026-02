# Animação esquelética com os Protagonists da KayKit (guri e guria) — Plano de implementação

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** trocar o personagem cartoon de partes rígidas pelos `Protagonists` da KayKit (Mystery Monthly Series 5, CC0), escolhidos no menu: o guri (`Protagonist_B`: boné laranja virado para trás, colete, bermuda e mochila) ou a guria (`Protagonist_A`: boné branco e azul, óculos, jaqueta rosa, short e mochila). Os dois são animados em tempo real por esqueleto (skinning na GPU), tocando as animações da KayKit direto dos `.glb`.

**Architecture:** um módulo sem GL (`skeleton.cpp`) faz a matemática do esqueleto: pose, amostragem de clipes, mistura, matrizes globais e de skinning, com quatérnio e matrizes próprios. Outro (`gltf_character.cpp`, com a biblioteca cgltf) lê do `.glb` a malha com pesos de osso, o esqueleto e os clipes. Um terceiro (`player_pose.cpp`, também sem GL) porta a lógica de escolha de pose de hoje: corrida, pulo, pouso, desvio, cambalhota e morte. Em `main.cpp`, `DrawPlayer()` envia as matrizes dos ossos como uniform e o vertex shader deforma a malha.

**Tech Stack:** C++11, OpenGL 3.3 core, GLSL 330, cgltf (MIT, header único).

**Spec:** não há documento de spec. As decisões vieram da conversa de 2026-12-07 (prévias renderizadas do personagem com a corrida da KayKit) e estão resumidas em "Decisões" abaixo. Leia também `CLAUDE.md` (regras eliminatórias) e o `DrawPlayer()` atual em `src/main.cpp`, cuja lógica de poses este plano porta.

## Decisões (já tomadas)

- **Personagens:** `Protagonist_B.glb` (guri, **padrão**) e `Protagonist_A.glb` (guria), de `KayKit_Mystery_Monthly_Series_5/10 - April 2025 - Protagonists/characters/` em `~/Downloads/KayKit_Mystery_Monthly_Series_5_(1.1).zip`, **sem modificação**. Os dois usam a mesma textura, `textures/protagonist_texture.png`, carregada uma vez com `LoadTextureImage` (a imagem embutida no `.glb` é ignorada). Todas as malhas são desenhadas (braços, mochila, corpo, cabeça, pernas e, na guria, a armação dos óculos), menos as primitivas de material `glass` (as lentes da guria). Esqueleto `Rig_Medium` com 23 juntas nos dois. B: 7842 triângulos, altura 2.32. A: 8730 triângulos sem as lentes, altura 2.33.
- **Escolha do personagem:** no MENU, um botão `Personagem: Guri` / `Personagem: Guria` alterna entre os dois. A escolha vale para as corridas seguintes até mudar de novo (não é salva em disco). O autotest usa o guri, a menos que o cenário escolha outro. Os dois personagens são carregados no início (com malha, VAO e clipes de cada um), e a troca não carrega nada.
- **Medidas do guri** (unidades do modelo, frente em +Z): repouso em y 0 a 2.32 (com o boné). Escala do desenho `k = PLAYER_HEIGHT / altura` (≈ 0.776). Correndo, em metros: x ±0.54 e z de −0.49 a +0.76 (braços balançando, aba do boné para trás, mochila). A guria tem medidas parecidas, e cada personagem usa a própria escala.
- **Animação em tempo real:** os clipes são lidos dos `.glb` que já estão em `data/kaykit/character-animations/` (`Rig_Medium_MovementBasic`, `MovementAdvanced`, `General`). A tradução de canais é feita pelo nome do nó. Canais de nós que não estão no esqueleto são ignorados. **A translação do nó `root` é descartada**, porque quem move o jogador é o jogo (o `Dodge_Left` anda 0.5 m no `root`). A translação de `hips` é mantida (a `Death_A` leva o quadril 0.45 para trás).
- **Trechos dos clipes** (os mesmos do `extract_run_cycle.py` de hoje):
  - corrida: `Running_A`, 0–0.8 s, fase `g_RunPhase / 2π`;
  - voo por fase `u`: `u ∈ [0, 0.30)` → `Jump_Start` 0.25→0.50 s, `[0.30, 0.75)` → `Jump_Idle` 0→0.55 s, `[0.75, 1]` → `Jump_Land` 0→0.15 s;
  - pouso: `Jump_Land` 0.15→0.45 s ao longo de `JUMP_LAND_TIME`;
  - desvio: `Dodge_Left`/`Dodge_Right` 0→0.2 s por `|lean|` (lean < 0 = `Dodge_Left`);
  - morte: `Death_A` 0→0.6 s ao longo de `DEATH_DURATION`.
- **Cambalhota:** continua procedural, porque a KayKit não tem rolamento (`Dodge_Forward` gira o quadril só 18°). A pose encolhida é `Jump_Start` em 0.25 s mais flexões extras em torno do eixo lateral, e o corpo gira 360° em torno do centro da bola. Os ângulos são ajustados até o teste do raio passar.
- **Caixa de colisão:** segue o **tronco, a cabeça (com o boné) e a mochila**, isto é, os vértices cujo osso de maior peso é `hips`, `spine`, `chest` ou `head`. Braços e pernas balançando ficam fora, como hoje (limitação documentada no `CLAUDE.md`). `PLAYER_HALF_WIDTH`/`PLAYER_HALF_DEPTH` passam a ser o maior valor que o teste de encaixe medir **entre os dois personagens**, arredondado para cima em 1 cm. A caixa é a mesma para os dois, então a jogabilidade não muda com a escolha. **Se a meia-profundidade medida passar de 0.45 m, parar e perguntar à dupla** antes de mudar a jogabilidade.
- **Sai:** `data/procedural/player.obj`, `model_player()` e os auxiliares `player_*` de `tools/gen_models.py`, `data/kaykit/*.txt`, `tools/extract_run_cycle.py`, a classe `RunCycle`, `MixAngles` e `JointAngles`. **Ficam:** `JumpAnim`, `LaneAnim` e `JumpAirPhase` (`animation.h`).

## Global Constraints

- **Proibido:** `glm::rotate`, `glm::scale`, `glm::translate`, `glm::lookAt`, `glm::perspective`, `glm::ortho` e `glu*`. Quatérnio → matriz e T·R·S são implementados por nós. GLM só para tipos e `value_ptr`.
- `include/matrices.h` define funções não-`inline` no header: **só `main.cpp` pode incluí-lo**. Módulos novos montam as matrizes com funções próprias.
- Commits de código feito por IA começam com `IA: `. O prompt de cada tarefa vai para `PROMPTS.md` e o brief do subagente para `docs/prompts/`, no mesmo commit.
- Código de terceiros com comentário `// FONTE: <url> (licença X)`. Assets novos listados em `data/FONTES.txt`, com o `License.txt` do pacote copiado.
- Todo `.cpp` novo entra em **três** lugares: `SOURCES` do `CMakeLists.txt`, o alvo `logic_tests` (se for sem GL) e a linha do `g++` do `Makefile.macOS`. Os `-I` novos também nos dois builds.
- C++11, sem warnings do nosso código (`-Wall`).
- Não editar `README.md`, `SPEC.md`, `third_party/imgui/`, `src/correcao.cpp`.
- Arrays de tamanho fixo nos shaders recebem o `#define` por `LoadShader()` (como `MAX_POINT_LIGHTS`), nunca escritos no `.glsl`.
- Toda a mudança acontece no branch `animacao-esqueletica`. Só entra na `main` com `logic_tests` OK e o E2E completo passando em macOS e Windows.

## Review Focus

1. **Troca de estado sem salto de pose** (corrida → pulo → pouso → desvio → cambalhota → morte, inclusive morrer no ar e trocar de faixa no meio do pulo): espera-se que nenhuma junta pule de um quadro para o outro. Teste `Test_PlayerPoseContinuous` (Tarefa 3).
2. **Tronco e cabeça fora da caixa de colisão** (boné virado para trás, mochila): espera-se que a morte aconteça quando o corpo encosta, não antes nem depois. Teste `Test_PlayerFitsCollisionBox` (Tarefa 3).
3. **Cambalhota sob a barreira alta** (vão de 1.1 m): espera-se que a bola, com boné e mochila, não atravesse visualmente a viga. Teste `Test_RollBallRadius` (Tarefa 3) e o E2E `roll_animation`.
4. **Pés entrando no chão ou no teto do trem** no pouso, no desvio e na morte: espera-se que os pés fiquem sobre o apoio. Teste `Test_FeetNotBelowGround` (Tarefa 3).
5. **Trocar de personagem entre corridas** (menu → "Jogar", morrer, "Menu", trocar, "Jogar"): espera-se que o novo personagem comece na pose de corrida, sem herdar o estado de animação do outro (pulo, desvio ou morte em andamento). E2E `character_select` (Tarefa 5).
6. **Outros objetos deformados por engano** (a uniform `skinned` vazando para moedas, trens ou partículas): espera-se que só o jogador seja deformado. Na Tarefa 4, `DrawObject()` sempre envia `skinned = 0`, e o E2E `showcase` é conferido visualmente.

---

### Task 1: Matemática do esqueleto (sem GL)

**Files:**
- Create: `include/skeleton.h`, `src/skeleton.cpp`
- Modify: `CMakeLists.txt` (`SOURCES` e `logic_tests`), `Makefile.macOS`
- Test: `tests/logic_tests.cpp`

**Interfaces:**
- Produces (em `skeleton.h`):
  - `struct Quat { float x, y, z, w; };` (ordem do glTF)
  - `struct JointTRS { glm::vec3 t; Quat r; glm::vec3 s; };`
  - `typedef std::vector<JointTRS> Pose;`
  - `struct Skeleton { std::vector<std::string> names; std::vector<int> parent; std::vector<JointTRS> rest; std::vector<glm::mat4> inverse_bind; int Find(const std::string& name) const; };` (`parent[i] < i`: pai sempre antes do filho; `-1` = raiz)
  - `struct Channel { int joint; enum Path { TRANSLATION, ROTATION, SCALE } path; std::vector<float> times; std::vector<glm::vec4> values; };`
  - `struct AnimationClip { std::string name; float duration; std::vector<Channel> channels; };`
  - `Quat Slerp(const Quat& a, const Quat& b, float t);` (caminho mais curto; nlerp quando `|dot| > 0.9995`)
  - `glm::mat4 QuatToMatrix(const Quat& q);`
  - `glm::mat4 JointLocalMatrix(const JointTRS& j);` (T·R·S)
  - `Pose RestPose(const Skeleton& s);`
  - `void SampleClip(const AnimationClip& c, float t, Pose* inout);` (sobrescreve só os canais do clipe; `t` limitado a `[0, duration]`; interpolação LINEAR, slerp na rotação)
  - `void BlendPoses(const Pose& a, const Pose& b, float w, Pose* out);` (`w = 0` → a, `w = 1` → b)
  - `void BlendJoints(const Pose& a, const Pose& b, float w, const std::vector<int>& joints, Pose* out);` (mistura só as juntas da lista)
  - `void GlobalMatrices(const Skeleton& s, const Pose& p, std::vector<glm::mat4>* out);`
  - `void SkinMatrices(const Skeleton& s, const std::vector<glm::mat4>& global, std::vector<glm::mat4>* out);` (`global[i] * inverse_bind[i]`)
  - `void RotateJointInModelSpace(const Skeleton& s, const std::vector<glm::mat4>& global, Pose* p, int joint, const glm::vec3& axis_model, float angle);`

- [ ] **Step 1: Escrever os testes que falham**

```cpp
static void Test_QuatToMatrixMatchesAxisAngle() {
    // 90° em torno de Y: (0, sin45, 0, cos45) leva +X para -Z
    glm::vec4 v = QuatToMatrix(Quat{0.f, 0.70710678f, 0.f, 0.70710678f}) * glm::vec4(1, 0, 0, 0);
    assert(Near(v.x, 0.f) && Near(v.z, -1.f));
}
static void Test_SlerpShortestPathAndEnds() {
    Quat a{0, 0, 0, 1}, b{0, 0, 0, -1};          // mesma rotação, sinais opostos
    Quat m = Slerp(a, b, 0.5f);
    assert(Near(std::fabs(m.w), 1.f));          // não passa pela volta de 360°
    Quat q{0, 0.70710678f, 0, 0.70710678f};
    assert(NearQuat(Slerp(a, q, 0.f), a) && NearQuat(Slerp(a, q, 1.f), q));
}
static void Test_SampleClipInterpolatesAndClamps() {
    // clipe de 1 junta, translação x de 0 (t = 0) a 2 (t = 1)
    // SampleClip em 0.25 → x = 0.5; em 5.0 → x = 2; em -1 → x = 0
}
static void Test_GlobalAndSkinMatricesOfChain() {
    // raiz em (0, 1, 0) e filha em (0, 1, 0) local: global da filha = (0, 2, 0)
    // com inverse_bind = inversa das globais de repouso, SkinMatrices(RestPose) = identidade (tolerância 1e-5)
}
static void Test_RotateJointInModelSpace() {
    // filha de uma raiz já girada 90° em Y; girar a filha 90° em torno do X DO MODELO
    // deve deixar a direção global do osso dela igual à de R_x(90°) aplicada à de repouso
}
```

- [ ] **Step 2: Rodar e ver falhar**

Run: `cmake --build build --target logic_tests && ./bin/<plataforma>/logic_tests`
Expected: erro de compilação (`skeleton.h` não existe)

- [ ] **Step 3: Implementar `skeleton.h`/`skeleton.cpp`** com as assinaturas acima. `RotateJointInModelSpace` faz `r_local ← inv(q_pai_global) · q(eixo, ângulo) · q_pai_global · r_local`, com `q_pai_global` tirado da parte de rotação de `global[parent]`.
- [ ] **Step 4: Rodar e ver passar**

Run: o mesmo do Step 2. Expected: `OK`.
- [ ] **Step 5: Commit**

```bash
git add include/skeleton.h src/skeleton.cpp tests/logic_tests.cpp CMakeLists.txt Makefile.macOS PROMPTS.md docs/prompts/
git commit -m "IA: matemática de esqueleto (pose, clipes, slerp, skinning) sem GL"
```

---

### Task 2: Leitor de glTF (cgltf) e assets

**Files:**
- Create: `third_party/cgltf/cgltf.h` (release estável mais recente, sem alterações além da 1ª linha `// FONTE: https://github.com/jkuhlmann/cgltf (licença MIT)`), `src/cgltf.cpp` (só `#define CGLTF_IMPLEMENTATION` + include, como `stb_image.cpp`), `include/gltf_character.h`, `src/gltf_character.cpp`
- Create (assets, sem modificação): `data/kaykit/protagonists/Protagonist_A.glb`, `data/kaykit/protagonists/Protagonist_B.glb`, `data/kaykit/protagonists/protagonist_texture.png`, `data/kaykit/protagonists/License.txt` (do zip `KayKit_Mystery_Monthly_Series_5_(1.1).zip`: os dois `.glb` de `10 - April 2025 - Protagonists/characters/`, a textura de `.../textures/` e o `License.txt` da raiz do pacote)
- Modify: `CMakeLists.txt`, `Makefile.macOS` (fontes e `-I third_party/cgltf`), `data/FONTES.txt` (entrada "KayKit Mystery Monthly Series 5 (1.1), Protagonists — Kay Lousberg, CC0")
- Test: `tests/logic_tests.cpp`

**Interfaces:**
- Consumes: `Skeleton`, `AnimationClip`, `Channel` (Tarefa 1)
- Produces (em `gltf_character.h`):
  - `struct SkinnedMeshData { std::vector<float> positions, normals, uvs; std::vector<unsigned char> joints; std::vector<float> weights; std::vector<unsigned int> indices; glm::vec3 bbox_min, bbox_max; Skeleton skeleton; };` (3, 3, 2, 4 e 4 componentes por vértice; `joints` em índices de `skeleton`; pesos somando 1)
  - `bool LoadSkinnedCharacter(const std::string& path, SkinnedMeshData* out, std::string* error);` (junta todas as malhas num buffer só; o esqueleto vem da skin, com o pai antes do filho; primitivas de material chamado `glass` são puladas, se houver)
  - `bool LoadClips(const std::string& path, const Skeleton& s, const std::vector<std::string>& names, std::vector<AnimationClip>* out, std::string* error);` (na ordem de `names`; falha se faltar algum; descarta `root`/translação e nós fora do esqueleto)
- Nos testes, um auxiliar `DataPath("data/...")` tenta `data/...` e `../../data/...`, porque os `logic_tests` rodam da raiz ou de `bin/<plataforma>`.

- [ ] **Step 1: Escrever os testes que falham**

```cpp
static void Test_LoadProtagonistB() {
    SkinnedMeshData m; std::string err;
    assert(LoadSkinnedCharacter(DataPath("data/kaykit/protagonists/Protagonist_B.glb"), &m, &err));
    assert(m.skeleton.names.size() == 23 && m.skeleton.Find("hips") >= 0 && m.skeleton.Find("head") >= 0);
    for (size_t i = 0; i < m.skeleton.parent.size(); ++i) assert(m.skeleton.parent[i] < (int)i);
    assert(m.indices.size() / 3 == 7842);
    assert(Near(m.bbox_min.y, 0.f, 0.02f) && Near(m.bbox_max.y, 2.32f, 0.02f));
    for (size_t v = 0; v < m.weights.size() / 4; ++v)  // pesos normalizados
        assert(Near(m.weights[4*v] + m.weights[4*v+1] + m.weights[4*v+2] + m.weights[4*v+3], 1.f, 1e-3f));
}
static void Test_LoadProtagonistA() {
    // mesmo esqueleto de 23 juntas (mesmos nomes do B); 8730 triângulos (as lentes, material "glass", ficam de fora);
    // bbox_max.y = 2.33 (±0.02)
}
static void Test_LoadPlayerClips() {
    // carrega Running_A, Jump_Start, Jump_Idle, Jump_Land (MovementBasic), Dodge_Left, Dodge_Right
    // (MovementAdvanced), Death_A (General); durações 0.80, 0.60, 1.07, 0.67, 0.40, 0.40, 0.80 (±0.01)
    // nenhum canal de translação na junta "root"; LoadClips com um nome inexistente devolve false
}
```

- [ ] **Step 2: Rodar e ver falhar.** Expected: erro de compilação.
- [ ] **Step 3: Implementar** com cgltf (`cgltf_parse_file` + `cgltf_load_buffers` + `cgltf_accessor_read_float`/`read_uint`). Se algum nó de malha tiver transformação diferente da identidade, retornar `false` com mensagem.
- [ ] **Step 4: Rodar e ver passar.** Expected: `OK`.
- [ ] **Step 5: Commit** `IA: leitor de glTF com cgltf (malha com pesos, esqueleto e clipes)`, com os assets, `FONTES.txt`, o prompt e o brief.

---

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

### Task 5: Escolha entre o guri e a guria no menu

**Files:**
- Modify: `src/main.cpp` (`Gui_Menu`/tela do MENU, função de troca), `src/autotest.cpp` (cenário novo)

**Interfaces:**
- Consumes: `g_Characters`, `g_PlayerCharacter` (Tarefa 4); `GuiButton()`, `StartRunFromMenu()`, `RestartRun()`
- Produces:
  - `void SelectPlayerCharacter(int index);`: põe `g_PlayerCharacter` (0 ou 1; outro valor é ignorado) e zera o estado de animação (`g_JumpAnim`, `g_LaneAnim`, `g_RunPhase`, `g_DeathTime`).
  - No MENU, entre "Jogar" e "Controles", o botão com rótulo `"Personagem: Guri"` ou `"Personagem: Guria"` (o rótulo é o personagem atual), que chama `SelectPlayerCharacter(1 - g_PlayerCharacter)`. Precisa caber na janela de 480x270 do `gui_small_window`.
  - Na tela do MENU, o personagem escolhido aparece correndo ao fundo, como a cena de hoje (o jogador já é desenhado atrás do menu).

- [ ] **Step 1: Escrever o cenário E2E `character_select` em `BuildScenarios()`** (com `start_in_menu`): foto do menu; clica `"Personagem: Guri"` → confere no `final_check`/`frame_hook` que `g_PlayerCharacter == 1` e fotografa; clica `"Jogar"`, corre 2 s sem spawn e fotografa; volta ao menu com P → "Menu", clica `"Personagem: Guria"` (volta ao guri) e "Jogar"; confere `g_PlayerCharacter == 0` e que não houve erro de GL.
- [ ] **Step 2: Rodar e ver falhar.** Run: `cd bin/<plataforma> && ./main --autotest character_select`. Expected: FAIL (botão "Personagem: Guri" não encontrado).
- [ ] **Step 3: Implementar** `SelectPlayerCharacter` e o botão.
- [ ] **Step 4: Rodar e ver passar**, abrir as fotos com Read (o personagem muda na cena) e rodar de novo `gui_small_window`, `menu_pause` e `gui_buttons`. Expected: todos `OK`.
- [ ] **Step 5: Commit** `IA: escolha entre o guri e a guria no menu`.

---

### Task 6: Documentação e verificação final

**Files:**
- Modify: `CLAUDE.md` (seção "GUI" e tabela "Controles" com o botão de personagem; requisitos "Malhas complexas", "Transformações", "Texturas" (a textura nova volta a somar 12 imagens); mapa de módulos; contrato C++ ↔ GLSL com as locations 3/4, `skinned`, `bone_matrices`, `MAX_BONES`; seção "Assets"; "Limitações" (braços/pernas fora da caixa de colisão)), `docs/PLANO-IMPLEMENTACAO.md` (tarefa nova), `PROMPTS.md`, `data/FONTES.txt` (tira `procedural/player.obj`)

- [ ] **Step 1:** Atualizar os documentos. `CLAUDE.md` deve deixar claro que a animação agora é esquelética, com as matrizes calculadas por código próprio, e que os personagens são assets CC0 da KayKit (não mais malha autoral), escolhidos no menu. A dupla precisa citar o botão no manual do `README.md` (a IA não escreve o README).
- [ ] **Step 2:** Rodar o E2E completo no Windows (MinGW, Debug e Release). Expected: todos `OK`, sem warnings.
- [ ] **Step 3: Commit** `IA: documenta a animação esquelética do personagem` e abrir o PR do branch `animacao-esqueletica` para a `main`.
