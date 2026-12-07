#ifndef _PLAYER_POSE_H
#define _PLAYER_POSE_H

#include <string>

#include <glm/vec3.hpp>

#include "animation.h"
#include "gltf_character.h"
#include "skeleton.h"

// Pose do jogador por esqueleto (sem OpenGL; testado em logic_tests): escolhe e
// mistura os clipes da KayKit (corrida, pulo, pouso, desvio, morte) e monta a
// cambalhota procedural, na mesma ordem de camadas do DrawPlayer() antigo.
// Tudo em unidades do modelo (a escala para metros é PlayerModelScale).

// Desenho do personagem (decisão da dupla, 2026-12-07): os dois são desenhados
// com PLAYER_DRAW_HEIGHT m de altura, menores que a caixa de colisão
// (PLAYER_HEIGHT), para o tronco, a cabeça com o boné e a mochila do guri
// caberem na caixa e a bola da cambalhota passar sob a barreira alta. É o
// maior valor (2 casas) em que o guri cumpre as duas coisas.
const float PLAYER_DRAW_HEIGHT = 1.26f; // m
// Centro do desenho em z (unidades do modelo), por personagem: o modelo é
// deslocado de -PlayerDrawCenterZ(personagem) em z (x fica em 0, o modelo é
// simétrico). Guri: o tronco, que corre inclinado para a frente, fica
// centrado na caixa. Guria: a frente da cabeça (aba do boné) fica dentro da
// caixa (|z| <= PLAYER_HALF_DEPTH correndo e desviando); a sobra fica toda
// atrás (o coque passa da caixa: limitação aceita pela dupla).
const float PLAYER_DRAW_CENTER_Z       = 0.16f; // guri (Protagonist_B)
const float PLAYER_DRAW_CENTER_Z_GURIA = 0.34f; // guria (Protagonist_A)

// Índices dos personagens (os mesmos de g_Characters em main.cpp).
const int PLAYER_CHARACTER_GURI  = 0; // Protagonist_B, padrão
const int PLAYER_CHARACTER_GURIA = 1; // Protagonist_A

// Centro do desenho em z do personagem (unidades do modelo).
float PlayerDrawCenterZ(int character);

// Game over: a queda (Death_A 0..DEATH_CLIP_END s) dura DEATH_DURATION s; nos
// primeiros DEATH_BLEND_TIME s sai da pose em que estava.
const float DEATH_DURATION   = 0.6f;
const float DEATH_BLEND_TIME = 0.15f;
// Pulo: amortecimento depois do pouso e misturas corrida -> voo -> pouso -> corrida.
const float JUMP_LAND_TIME       = 0.25f; // s de amortecimento depois de pousar
const float JUMP_TAKEOFF_BLEND   = 0.15f; // fração do voo para sair da corrida
const float JUMP_LAND_BLEND_IN   = 0.25f; // fração do pouso para sair da pose do voo
const float JUMP_LAND_BLEND_OUT  = 0.5f;  // a partir desta fração do pouso, volta à corrida
// Rolamento = cambalhota para a frente (só desenho; a colisão continua sendo a
// caixa de PLAYER_ROLL_HEIGHT). Fase p = 0..1 ao longo de ROLL_DURATION: o
// corpo se encolhe em [0, ROLL_TUCK_IN], gira 360 graus em torno do eixo X do
// modelo em [ROLL_SPIN_START, ROLL_SPIN_END] e estica de volta em
// [ROLL_TUCK_OUT, 1]. Encolhido, gira em torno de (0, ROLL_CENTER_Y,
// ROLL_CENTER_Z) da pose encolhida, posto a ROLL_CENTER_HEIGHT do chão
// (unidades do modelo). Com PLAYER_DRAW_HEIGHT, a bola do guri cabe em
// ROLL_RADIUS (m) em volta do centro e o topo fica abaixo de 2*ROLL_RADIUS: passa
// sob a barreira alta (Test_RollBallRadius; ajustados por busca para o guri).
const float ROLL_TUCK_IN        = 0.15f;
const float ROLL_TUCK_OUT       = 0.85f;
const float ROLL_SPIN_START     = 0.05f;
const float ROLL_SPIN_END       = 0.95f;
const float ROLL_RADIUS         = 0.54f; // m
const float ROLL_CENTER_Y       = 1.18f; // centro da bola na pose encolhida (modelo)
const float ROLL_CENTER_Z       = 0.21f;
const float ROLL_CENTER_HEIGHT  = 0.98f; // altura do centro sobre o chão (modelo)
// Pose encolhida: Jump_Start em TUCK_CLIP_TIME s mais giros extras em torno do
// X do modelo (rad; positivo leva +Y para +Z, a frente do modelo).
const float TUCK_CLIP_TIME = 0.25f;
const float TUCK_SPINE     = 0.0f;  // tronco para a frente (curvar aumenta a bola)
const float TUCK_HEAD      = 0.40f; // cabeça para a frente
const float TUCK_THIGH     = -2.37f; // coxas junto ao peito
const float TUCK_SHIN      = 0.95f; // dobra os joelhos
const float TUCK_ARM       = -1.17f; // braços à frente

// Trechos dos clipes (s), os mesmos de tools/extract_run_cycle.py.
const float RUN_CLIP_END        = 0.8f;  // Running_A 0..0.8 s = uma volta de g_RunPhase
const float JUMP_AIR_START_U    = 0.30f; // u em [0, 0.30): Jump_Start 0.25 -> 0.50 s
const float JUMP_AIR_IDLE_U     = 0.75f; // u em [0.30, 0.75): Jump_Idle 0 -> 0.55 s; depois Jump_Land 0 -> 0.15 s
const float JUMP_AIR_SEAM_BLEND = 0.1f; // largura (em u) da mistura em cada emenda de trechos
const float JUMP_START_T0 = 0.25f, JUMP_START_T1 = 0.50f;
const float JUMP_IDLE_T1  = 0.55f;
const float JUMP_LAND_AIR_T1 = 0.15f;    // voo: Jump_Land 0 -> 0.15 s; pouso: 0.15 -> 0.45 s
const float JUMP_LAND_T1     = 0.45f;
const float DODGE_CLIP_END   = 0.2f;     // Dodge_Left/Right 0 -> 0.2 s por |lean|
const float DEATH_CLIP_END   = 0.6f;     // Death_A 0 -> 0.6 s ao longo de DEATH_DURATION

struct PlayerClips {
    AnimationClip run, jump_start, jump_idle, jump_land, dodge_left, dodge_right, death;
};

// Carrega os 7 clipes de data_dir/kaykit/character-animations/*.glb ligados às
// juntas de `s` (cada personagem tem a sua ordem de juntas: carregue uma vez
// por personagem). data_dir é a pasta "data" (ex.: "../../data").
bool LoadPlayerClips(const std::string& data_dir, const Skeleton& s, PlayerClips* out, std::string* error);

struct PlayerPoseInput {
    bool grounded;
    float run_phase;   // fase da passada (rad; 2*pi = uma volta)
    JumpAnim jump;
    float lean;        // LaneAnim::lean, -1..1
    float roll_phase;  // < 0 = não está rolando; senão 0..1
    bool dead;
    float death_time;  // s desde o game over
};

// pose: transformações locais das juntas. lift: subida do corpo inteiro
// (unidades do modelo), somada ao y de cada vértice posado. spin: giro da
// cambalhota (rad, em torno do eixo X do modelo, positivo = o alto vai para
// +Z) em torno de spin_center, que está no mesmo espaço dos vértices posados
// já somados ao lift. Vértice desenhado = Rx(spin) em torno de spin_center de
// (S·v + (0, lift, 0)), com os pés de repouso em y = 0 = chão; depois o centro
// do desenho vai para a origem (z - PlayerDrawCenterZ(personagem)) e a escala é
// PlayerModelScale.
struct PlayerPoseOutput {
    Pose pose;
    float lift;
    float spin;
    glm::vec3 spin_center;
};

// O lift do voo, do pouso e do desvio vem dos vértices dos pés (osso de maior
// peso foot.* ou toes.*, skinning na CPU); na morte, de todos os vértices.
void ComputePlayerPose(const SkinnedMeshData& mesh, const PlayerClips& c, const PlayerPoseInput& in, PlayerPoseOutput* out);

// PLAYER_DRAW_HEIGHT / altura do modelo em repouso.
float PlayerModelScale(const SkinnedMeshData& m);

#endif // _PLAYER_POSE_H
