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

