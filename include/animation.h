#ifndef ANIMATION_H
#define ANIMATION_H

// Estado das animações do jogador (sem OpenGL; testado em logic_tests): em
// que ponto do pulo ele está e quanto tomba na troca de faixa. A pose em si
// (clipes da KayKit no esqueleto do personagem) é montada em player_pose.cpp.

// Pulo: em que ponto do voo o jogador está e há quanto tempo pousou.
//
// A fase do voo vem da velocidade vertical, não do relógio: u = (v0 - vy) /
// (2 v0), com v0 a velocidade na saída do chão. u = 0 na decolagem, 0.5 no
// topo e 1 de volta à altura de onde saiu; assim a mesma animação serve para
// o pulo comum e para o pulo alto do tênis. Quem cai de um teto sem pular
// (vy = 0 na saída) começa no meio do voo (u = 0.5).
float JumpAirPhase(float vy, float v0);

// Quanto a fase mostrada do voo pode avançar por segundo. Ela só avança (nunca
// volta) e vai atrás de JumpAirPhase com esse limite: o teto do túnel (zera vy
// de uma vez) e o rolamento no ar (vy = -JUMP_VELOCITY de uma vez) não fazem a
// pose saltar. O pulo comum avança ~1.4/s, o do tênis ~0.9/s.
const float JUMP_PHASE_MAX_RATE = 4.0f;

struct JumpAnim
{
    bool  airborne;    // no ar no último Step()
    float v0;          // velocidade vertical no 1º quadro no ar (> 0)
    float start_u;     // fase do voo na saída (0 pulando, 0.5 caindo de um teto)
    float u;           // fase do voo mostrada (veja JUMP_PHASE_MAX_RATE)
    float land_time;   // segundos desde o pouso, ou < 0 fora do amortecimento
    float land_from_u; // fase do voo no instante do pouso

    JumpAnim() : airborne(false), v0(1.0f), start_u(0.0f), u(0.0f),
                 land_time(-1.0f), land_from_u(1.0f) {}

    // Uma vez por quadro de jogo (só quando o jogo anda). jump_velocity é a
    // velocidade do pulo comum, usada como v0 quando ele sai do chão sem
    // subir (cai de um teto). O amortecimento dura land_duration segundos.
    void Step(bool grounded, float vy, float dt, float jump_velocity, float land_duration);
};

// Troca de faixa: inclinação do desvio, em [-1, 1] (< 0 = indo para x menor,
// > 0 = para x maior; 0 = corrida). Enquanto o jogador anda para a faixa alvo
// ela vai para -1 ou +1, e depois volta a 0, sempre a no máximo
// LANE_LEAN_RATE por segundo: começa e termina sem tranco, e trocar de lado no
// meio do caminho passa por 0 em vez de saltar.
const float LANE_LEAN_RATE = 10.0f;

struct LaneAnim
{
    float lean;

    LaneAnim() : lean(0.0f) {}

    // Uma vez por quadro de jogo (só quando o jogo anda), com a posição
    // lateral atual e a da faixa alvo.
    void Step(float x, float target_x, float dt);
};

#endif // ANIMATION_H
