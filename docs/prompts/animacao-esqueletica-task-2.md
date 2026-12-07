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

