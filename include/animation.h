#ifndef ANIMATION_H
#define ANIMATION_H

// Animações por quadros-chave (sem OpenGL; testado em logic_tests).
//
// As tabelas vêm de data/kaykit/*.txt, geradas por tools/extract_run_cycle.py
// a partir da KayKit Character Animations (CC0): para cada quadro, a variação
// de altura do quadril e, para cada parte do personagem, ângulos (x, y, z) em
// radianos com R = Rz(z) * Ry(y) * Rx(x), relativos à parte-mãe.
//   - run_cycle.txt ("Running_A", cabeçalho run_cycle): ciclo fechado (depois
//     do último quadro vem o primeiro), amostrado com Sample();
//   - jump_air.txt e jump_land.txt (trechos de Jump_Start/Idle/Land,
//     cabeçalho clip): trechos com começo e fim, amostrados com SampleClamped();
//   - dodge_left.txt e dodge_right.txt (trechos de Dodge_Left/Right, clip):
//     da corrida ao desvio completo para cada lado, na troca de faixa;
//   - death.txt (trecho de Death_A, clip com "dz"): a queda do game over. Com
//     "dz" no fim do cabeçalho, cada quadro traz também o deslocamento do
//     quadril para a frente (depois do dy).
// Nos dois casos a interpolação entre quadros é linear.

#include <istream>
#include <string>
#include <vector>

struct JointAngles
{
    float x, y, z;
};

class RunCycle
{
public:
    RunCycle() : frames_(0), parts_(0), has_dz_(false) {}

    // Lê a tabela (linhas iniciadas por '#' são comentários). Em caso de erro
    // devolve false, preenche *error e deixa o ciclo vazio.
    bool Parse(std::istream& in, std::string* error);
    bool LoadFile(const std::string& path, std::string* error);

    bool Empty() const { return frames_ == 0; }
    int  FrameCount() const { return frames_; }
    int  PartCount() const { return parts_; }

    // Índice da parte com esse nome, ou -1.
    int FindPart(const std::string& name) const;

    // Trecho não cíclico: t em [0, 1] vai do primeiro ao último quadro (fora
    // disso, fica no quadro da ponta; NaN = primeiro quadro). hip_dy e hip_dz
    // (se não forem NULL) recebem o deslocamento do quadril (0 sem a coluna).
    void SampleClamped(float t, std::vector<JointAngles>* out, float* hip_dy = NULL,
                       float* hip_dz = NULL) const;

    // Amostra o ciclo em 'cycles' voltas (qualquer real: só a parte
    // fracionária importa). out recebe PartCount() ângulos; hip_dy (se não
    // for NULL), a variação de altura do quadril em metros do modelo. Cada
    // ângulo é interpolado pelo caminho mais curto (sem dar a volta de 2*pi).
    void Sample(float cycles, std::vector<JointAngles>* out, float* hip_dy) const;

private:
    int frames_;
    int parts_;
    std::vector<std::string> names_;
    bool has_dz_;
    std::vector<float> hip_dy_;        // [quadro]
    std::vector<float> hip_dz_;        // [quadro] (zeros sem a coluna dz)
    std::vector<JointAngles> angles_;  // [quadro * parts_ + parte]
};

// a + (b - a) * t ângulo a ângulo, pelo caminho mais curto (tabelas
// diferentes podem guardar o mesmo ângulo com 2*pi de diferença).
JointAngles MixAngles(const JointAngles& a, const JointAngles& b, float t);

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
