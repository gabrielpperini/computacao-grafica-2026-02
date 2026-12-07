#include "player_pose.h"

#include <algorithm>
#include <cmath>
#include <vector>

// Não incluir matrices.h aqui (só o main.cpp pode): este módulo só mistura
// poses; as matrizes vêm de skeleton.cpp.

namespace {

float SmoothStep01(float e0, float e1, float x)
{
    float t = std::min(std::max((x - e0) / (e1 - e0), 0.0f), 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Pose de repouso com o clipe amostrado em t por cima.
Pose ClipPose(const Skeleton& s, const AnimationClip& c, float t)
{
    Pose p = RestPose(s);
    SampleClip(c, t, &p);
    return p;
}

// Trecho k do voo (0 = Jump_Start, 1 = Jump_Idle, 2 = Jump_Land) na fase u,
// com u limitado ao intervalo do trecho.
Pose FlightSegment(const Skeleton& s, const PlayerClips& c, int k, float u)
{
    if (k == 0) {
        const float f = std::min(std::max(u / JUMP_AIR_START_U, 0.0f), 1.0f);
        return ClipPose(s, c.jump_start, JUMP_START_T0 + (JUMP_START_T1 - JUMP_START_T0) * f);
    }
    if (k == 1) {
        const float f = std::min(std::max((u - JUMP_AIR_START_U) / (JUMP_AIR_IDLE_U - JUMP_AIR_START_U), 0.0f), 1.0f);
        return ClipPose(s, c.jump_idle, JUMP_IDLE_T1 * f);
    }
    const float f = std::min(std::max((u - JUMP_AIR_IDLE_U) / (1.0f - JUMP_AIR_IDLE_U), 0.0f), 1.0f);
    return ClipPose(s, c.jump_land, JUMP_LAND_AIR_T1 * f);
}

// Voo pela fase u (0 = decolagem, 1 = de volta à altura de saída): trechos de
// Jump_Start, Jump_Idle e Jump_Land (veja JUMP_AIR_*). Os clipes não emendam
// exatamente: perto de cada emenda (JUMP_AIR_SEAM_BLEND de largura em u) o fim
// de um trecho se mistura com o começo do seguinte.
Pose FlightPose(const Skeleton& s, const PlayerClips& c, float u)
{
    if (!(u > 0.0f)) u = 0.0f;
    if (u > 1.0f) u = 1.0f;
    const float seams[2] = {JUMP_AIR_START_U, JUMP_AIR_IDLE_U};
    const float h = 0.5f * JUMP_AIR_SEAM_BLEND;
    for (int k = 0; k < 2; ++k)
        if (u > seams[k] - h && u < seams[k] + h) {
            Pose out;
            BlendPoses(FlightSegment(s, c, k, u), FlightSegment(s, c, k + 1, u),
                       SmoothStep01(seams[k] - h, seams[k] + h, u), &out);
            return out;
        }
    return FlightSegment(s, c, u < seams[0] ? 0 : (u < seams[1] ? 1 : 2), u);
}

// Junta de maior peso do vértice v.
int DominantJoint(const SkinnedMeshData& m, size_t v)
{
    int best = 0;
    for (int i = 1; i < 4; ++i)
        if (m.weights[4 * v + i] > m.weights[4 * v + best]) best = i;
    return m.joints[4 * v + best];
}

// Só posiciona o DESENHO no chão (visual); não é teste de interseção de jogo
// (esses ficam em src/collisions.cpp).
// Menor y dos vértices posados (skinning na CPU, a mesma soma ponderada do
// shader) entre os índices de `verts`, ou de todos se `verts` for NULL.
float LowestVertex(const SkinnedMeshData& m, const Pose& p, const std::vector<int>* verts)
{
    std::vector<glm::mat4> g, skin;
    GlobalMatrices(m.skeleton, p, &g);
    SkinMatrices(m.skeleton, g, &skin);
    const size_t n = verts ? verts->size() : m.positions.size() / 3;
    float lo = 1e30f;
    for (size_t i = 0; i < n; ++i) {
        const size_t v = verts ? (size_t)(*verts)[i] : i;
        const glm::vec4 x(m.positions[3 * v], m.positions[3 * v + 1], m.positions[3 * v + 2], 1.0f);
        float y = 0.0f;
        for (int k = 0; k < 4; ++k) {
            const float w = m.weights[4 * v + k];
            if (w > 0.0f) y += w * (skin[m.joints[4 * v + k]] * x).y;
        }
        lo = std::min(lo, y);
    }
    return lo;
}

// Menor y de todos os vértices desenhados: posados, somados ao lift e girados
// de `spin` em torno do X do modelo passando por `center` (como no desenho).
float LowestVertexSpun(const SkinnedMeshData& m, const Pose& p, float lift, float spin, const glm::vec3& center)
{
    std::vector<glm::mat4> g, skin;
    GlobalMatrices(m.skeleton, p, &g);
    SkinMatrices(m.skeleton, g, &skin);
    const float cs = std::cos(spin), sn = std::sin(spin);
    float lo = 1e30f;
    for (size_t v = 0; v < m.positions.size() / 3; ++v) {
        const glm::vec4 x(m.positions[3 * v], m.positions[3 * v + 1], m.positions[3 * v + 2], 1.0f);
        glm::vec4 q(0.0f);
        for (int k = 0; k < 4; ++k) {
            const float w = m.weights[4 * v + k];
            if (w > 0.0f) q += w * (skin[m.joints[4 * v + k]] * x);
        }
        const float y = q.y + lift - center.y, z = q.z - center.z;
        lo = std::min(lo, center.y + cs * y - sn * z);
    }
    return lo;
}

// Pés de cada malha, calculados uma vez (não mudam entre quadros): vértices
// cujo osso de maior peso é foot.* ou toes.*, e a altura do mais baixo deles
// na pose de repouso ("no chão"). Guardados pelo endereço da malha (cada
// personagem do jogo e dos testes vive o programa inteiro); o número de
// vértices confere que é a mesma malha.
struct FeetCache {
    const SkinnedMeshData* mesh;
    size_t vertex_count;
    std::vector<int> feet;
    float rest_feet;
};

const FeetCache& FeetOf(const SkinnedMeshData& mesh)
{
    static std::vector<FeetCache> cache;
    const size_t n = mesh.positions.size() / 3;
    for (size_t i = 0; i < cache.size(); ++i)
        if (cache[i].mesh == &mesh && cache[i].vertex_count == n) return cache[i];
    FeetCache fc;
    fc.mesh = &mesh;
    fc.vertex_count = n;
    const Skeleton& s = mesh.skeleton;
    std::vector<int> foot_joints;
    const char* const foot_names[4] = {"foot.l", "foot.r", "toes.l", "toes.r"};
    for (int i = 0; i < 4; ++i)
        if (s.Find(foot_names[i]) >= 0) foot_joints.push_back(s.Find(foot_names[i]));
    for (size_t v = 0; v < n; ++v)
        if (std::find(foot_joints.begin(), foot_joints.end(), DominantJoint(mesh, v)) != foot_joints.end())
            fc.feet.push_back((int)v);
    fc.rest_feet = LowestVertex(mesh, RestPose(s), &fc.feet);
    cache.push_back(fc);
    return cache.back();
}

// Gira a junta em torno do X do modelo, com as matrizes globais da pose atual.
void RotateX(const Skeleton& s, Pose* p, int joint, float angle)
{
    if (joint < 0) return;
    std::vector<glm::mat4> g;
    GlobalMatrices(s, *p, &g);
    RotateJointInModelSpace(s, g, p, joint, glm::vec3(1.0f, 0.0f, 0.0f), angle);
}

// Pose encolhida da cambalhota: Jump_Start em TUCK_CLIP_TIME mais flexões
// extras em torno do X do modelo (pai antes do filho).
Pose TuckPose(const Skeleton& s, const PlayerClips& c)
{
    Pose p = ClipPose(s, c.jump_start, TUCK_CLIP_TIME);
    RotateX(s, &p, s.Find("spine"), TUCK_SPINE);
    RotateX(s, &p, s.Find("head"), TUCK_HEAD);
    const char* const thighs[2] = {"upperleg.l", "upperleg.r"};
    const char* const shins[2] = {"lowerleg.l", "lowerleg.r"};
    const char* const arms[2] = {"upperarm.l", "upperarm.r"};
    for (int i = 0; i < 2; ++i) RotateX(s, &p, s.Find(thighs[i]), TUCK_THIGH);
    for (int i = 0; i < 2; ++i) RotateX(s, &p, s.Find(shins[i]), TUCK_SHIN);
    for (int i = 0; i < 2; ++i) RotateX(s, &p, s.Find(arms[i]), TUCK_ARM);
    return p;
}

} // namespace

bool LoadPlayerClips(const std::string& data_dir, const Skeleton& s, PlayerClips* out, std::string* error)
{
    const std::string dir = data_dir + "/kaykit/character-animations/";
    std::vector<std::string> basic;
    basic.push_back("Running_A");
    basic.push_back("Jump_Start");
    basic.push_back("Jump_Idle");
    basic.push_back("Jump_Land");
    std::vector<std::string> advanced;
    advanced.push_back("Dodge_Left");
    advanced.push_back("Dodge_Right");
    std::vector<std::string> general(1, "Death_A");
    std::vector<AnimationClip> b, a, g;
    if (!LoadClips(dir + "Rig_Medium_MovementBasic.glb", s, basic, &b, error)) return false;
    if (!LoadClips(dir + "Rig_Medium_MovementAdvanced.glb", s, advanced, &a, error)) return false;
    if (!LoadClips(dir + "Rig_Medium_General.glb", s, general, &g, error)) return false;
    out->run = b[0];
    out->jump_start = b[1];
    out->jump_idle = b[2];
    out->jump_land = b[3];
    out->dodge_left = a[0];
    out->dodge_right = a[1];
    out->death = g[0];
    return true;
}

float PlayerDrawCenterZ(int character)
{
    return character == PLAYER_CHARACTER_GURIA ? PLAYER_DRAW_CENTER_Z_GURIA : PLAYER_DRAW_CENTER_Z;
}

float PlayerModelScale(const SkinnedMeshData& m)
{
    return PLAYER_DRAW_HEIGHT / (m.bbox_max.y - m.bbox_min.y);
}

// Camadas, na ordem do DrawPlayer() antigo: corrida; voo ou pouso; desvio;
// cambalhota; morte. Cada uma mistura por cima da anterior.
void ComputePlayerPose(const SkinnedMeshData& mesh, const PlayerClips& c, const PlayerPoseInput& in, PlayerPoseOutput* out)
{
    const Skeleton& s = mesh.skeleton;
    const FeetCache& fc = FeetOf(mesh);
    const std::vector<int>& feet = fc.feet;
    const float rest_feet = fc.rest_feet;
    // Subida que põe o ponto mais baixo dos pés da pose na altura de repouso.
    auto feet_on_ground = [&](const Pose& p) { return rest_feet - LowestVertex(mesh, p, &feet); };

    // Game over: quanto da queda mostrar (0 = pose de antes, 1 = a do clipe).
    const float death_w = in.dead ? SmoothStep01(0.0f, DEATH_BLEND_TIME, in.death_time) : 0.0f;

    // Corrida (sempre amostrada: é a base das misturas). Fase em voltas.
    float cycles = in.run_phase / 6.2831853f;
    if (!(cycles == cycles)) cycles = 0.0f; // NaN
    cycles -= std::floor(cycles);
    Pose pose = ClipPose(s, c.run, cycles * RUN_CLIP_END);
    float lift = 0.0f;

    const JumpAnim& jump = in.jump;
    if (!in.grounded) {
        // No ar: pose do voo na fase u; sai da corrida no começo do voo.
        const Pose air = FlightPose(s, c, jump.u);
        const float w = SmoothStep01(jump.start_u, jump.start_u + JUMP_TAKEOFF_BLEND, jump.u);
        const float air_lift = feet_on_ground(air);
        BlendPoses(pose, air, w, &pose);
        lift += (air_lift - lift) * w;
    } else if (jump.land_time >= 0.0f) {
        // Pousou: amortecimento, saindo da última pose do voo e voltando à corrida.
        const float t = std::min(jump.land_time / JUMP_LAND_TIME, 1.0f);
        Pose land = ClipPose(s, c.jump_land, JUMP_LAND_AIR_T1 + (JUMP_LAND_T1 - JUMP_LAND_AIR_T1) * t);
        const Pose from = FlightPose(s, c, jump.land_from_u);
        BlendPoses(from, land, SmoothStep01(0.0f, JUMP_LAND_BLEND_IN, t), &land);
        const float land_lift = feet_on_ground(land);
        const float w = 1.0f - SmoothStep01(JUMP_LAND_BLEND_OUT, 1.0f, t);
        BlendPoses(land, pose, 1.0f - w, &pose);
        lift = land_lift + (lift - land_lift) * (1.0f - w);
    }

    // Troca de faixa: o modelo é desenhado girado 180 graus, então lean < 0
    // (x menor na pista) é o lado esquerdo dele, Dodge_Left.
    if (in.lean != 0.0f) {
        const float amount = std::min(std::fabs(in.lean), 1.0f);
        Pose dodge = ClipPose(s, in.lean < 0.0f ? c.dodge_left : c.dodge_right, amount * DODGE_CLIP_END);
        // O deslocamento do quadril para o lado e para a frente no clipe não é
        // usado (o x do jogador faz a troca de faixa); só a altura fica.
        const int hips = s.Find("hips");
        if (hips >= 0) {
            dodge[hips].t.x = s.rest[hips].t.x;
            dodge[hips].t.z = s.rest[hips].t.z;
        }
        const float w = SmoothStep01(0.0f, 1.0f, amount);
        if (in.grounded && jump.land_time < 0.0f) {
            const float dodge_lift = feet_on_ground(dodge);
            BlendPoses(pose, dodge, w, &pose);
            lift += (dodge_lift - lift) * w;
        } else {
            // No ar e no pouso: só o tronco e a cabeça tombam para o lado.
            std::vector<int> upper;
            const char* const names[3] = {"spine", "chest", "head"};
            for (int i = 0; i < 3; ++i)
                if (s.Find(names[i]) >= 0) upper.push_back(s.Find(names[i]));
            BlendJoints(pose, dodge, w, upper, &pose);
        }
    }

    // (Só assenta o desenho no chão; não é colisão de jogo: veja src/collisions.cpp.)
    // As misturas (slerp nas juntas, lerp no lift) podem baixar um pouco os
    // pés entre duas poses que estavam no chão: a pose misturada também não
    // entra no chão. Antes da cambalhota, que posiciona a bola por conta própria.
    lift = std::max(lift, -LowestVertex(mesh, pose, &feet));

    // Cambalhota: tuck = quanto está encolhido (0..1), spin = giro; os dois
    // somem na queda do game over.
    const bool rolling = in.roll_phase >= 0.0f;
    const float p = rolling ? std::min(in.roll_phase, 1.0f) : 0.0f;
    const float tuck = (rolling ? SmoothStep01(0.0f, ROLL_TUCK_IN, p) * (1.0f - SmoothStep01(ROLL_TUCK_OUT, 1.0f, p)) : 0.0f)
                     * (1.0f - death_w);
    // Na morte o giro volta a 0 pelo caminho mais curto (|giro| <= pi): quem
    // morre no fim da cambalhota não dá uma volta inteira para trás.
    float spin = rolling ? 6.2831853f * SmoothStep01(ROLL_SPIN_START, ROLL_SPIN_END, p) : 0.0f;
    if (in.dead && spin > 3.14159265f) spin -= 6.2831853f;
    spin *= 1.0f - death_w;
    if (tuck > 0.0f)
        BlendPoses(pose, TuckPose(s, c), tuck, &pose);
    // O ponto (0, ROLL_CENTER_Y, ROLL_CENTER_Z) da pose encolhida vai para a
    // altura ROLL_CENTER_HEIGHT; o giro é em torno dele.
    lift = lift * (1.0f - tuck) + (ROLL_CENTER_HEIGHT - ROLL_CENTER_Y) * tuck;
    glm::vec3 center(0.0f, ROLL_CENTER_HEIGHT * tuck, ROLL_CENTER_Z * tuck);

    // Game over: queda da KayKit por cima de tudo; nenhum vértice abaixo do chão.
    if (in.dead) {
        const Pose death = ClipPose(s, c.death, DEATH_CLIP_END * std::min(in.death_time / DEATH_DURATION, 1.0f));
        const float death_lift = std::max(0.0f, -LowestVertex(mesh, death, NULL));
        BlendPoses(pose, death, death_w, &pose);
        lift += (death_lift - lift) * death_w;
        // Na mistura, a pose intermediária também não entra no chão.
        lift = std::max(lift, -LowestVertex(mesh, pose, NULL));
        // Morreu rolando: o corpo ainda está girado em torno do centro da
        // bola; sobe tudo (lift e centro juntos) até o vértice mais baixo,
        // já girado, ficar no chão.
        if (spin != 0.0f) {
            const float below = -LowestVertexSpun(mesh, pose, lift, spin, center);
            if (below > 0.0f) {
                lift += below;
                center.y += below;
            }
        }
    }

    out->pose = pose;
    out->lift = lift;
    out->spin = spin;
    out->spin_center = center;
}
