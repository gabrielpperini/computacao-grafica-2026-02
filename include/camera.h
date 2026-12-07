#ifndef _CAMERA_H
#define _CAMERA_H

#include <functional>
#include <vector>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "collisions.h"
#include "track.h"

// Câmeras do Rail Rush. Sem OpenGL: devolvem só a pose (posição, view vector e
// up), que main.cpp transforma em matriz com Matrix_Camera_View().

struct CameraPose {
    glm::vec4 position;     // ponto c (w = 1)
    glm::vec4 view_vector;  // sentido para onde a câmera olha (w = 0)
    glm::vec4 up;           // vetor "up" (w = 0)
};

// Parâmetros da câmera em 3ª pessoa (m, no referencial da pista do jogador).
const float CAMERA_BACK            = 6.0f;  // recuo atrás do jogador (ao longo da pista), fora do túnel
const float CAMERA_HEIGHT          = 3.5f;  // altura acima do chão, fora do túnel
const float CAMERA_TUNNEL_BACK     = 4.0f;  // dentro do túnel: mais perto ...
const float CAMERA_TUNNEL_HEIGHT   = 2.2f;  // ... e mais baixa, para não atravessar o teto
const float CAMERA_LOOK_AHEAD      = 4.0f;  // olha para o ponto da pista 4 m à frente do jogador ...
const float CAMERA_LOOK_HEIGHT     = 1.0f;  // ... + up*1
const float CAMERA_LATERAL_FACTOR  = 1.0f / 3.0f; // fração do deslocamento lateral seguida
const float CAMERA_SMOOTHING_RATE  = 6.0f;  // 1/s, em (1 - exp(-rate*dt))

// Desvio dos obstáculos altos (trens, rampas). No túnel a câmera fica a 2.2 m,
// abaixo do teto dos trens (3.2 m), e a 1/3 da lateral do jogador: com ele numa
// faixa externa e um trem na do meio, ela ficaria DENTRO do trem. O alvo
// lateral é então empurrado para fora das caixas (infladas por
// CAMERA_SOLID_CLEARANCE) que cruzam o trecho [câmera, jogador + LOOKAHEAD]
// na altura da câmera; como a suavização leva um tempo, o trecho à frente
// faz ela desviar ANTES de o trem chegar até ela. Por segurança, a lateral
// já suavizada nunca fica a menos de CAMERA_SOLID_MIN_CLEARANCE de uma caixa
// no ponto da câmera (cobre o plano near, a 0.3 m).
const float CAMERA_SOLID_CLEARANCE          = 0.5f;  // m, folga lateral do alvo
const float CAMERA_SOLID_MIN_CLEARANCE      = 0.35f; // m, folga mínima garantida
const float CAMERA_SOLID_VERTICAL_CLEARANCE = 0.25f; // m: fora do túnel (3.5 m) o teto do trem (3.2 m) não conta
const float CAMERA_SOLID_LOOKAHEAD          = 14.0f; // m à frente do jogador

// Lateral mais próxima de "lateral" que fica fora de todas as caixas de solids
// (coordenadas de pista) que cruzam [s_min, s_max] em z e a altura cam_y,
// infladas por clearance em x. Sem caixa no caminho devolve "lateral".
float CameraLateralClearOf(float lateral, float cam_y, float s_min, float s_max, float clearance,
                           const std::vector<AABB>* solids);

// Câmera look-at em 3ª pessoa, atrás e acima do jogador.
//
// A suavização exponencial pos += (alvo - pos) * (1 - exp(-6*dt)) é aplicada ao
// deslocamento da câmera no referencial da pista do jogador (lateral, altura e
// recuo), e não à posição no mundo: assim o avanço ao longo da pista não fica
// atrasado proporcionalmente à velocidade (seriam ~5 m a 30 m/s) e o resultado
// é exatamente independente do dt para alvos constantes. Trocas de faixa e a
// entrada/saída do túnel são suaves; a câmera segue só 1/3 do deslocamento
// lateral do jogador (não "pula" de faixa). A altura do pulo não é seguida,
// mas a altura do CHÃO sob o jogador (ground_y: rampa ou teto de trem,
// Tarefa 4.4) é, também suavizada: em cima do trem a câmera sobe junto e
// olha para o jogador lá em cima, em vez de para a lateral do trem.
//
// Curvas (Tarefa 4.1): a câmera fica SOBRE a pista, no ponto s - recuo, e olha
// para o ponto da pista em s + CAMERA_LOOK_AHEAD (como um vagão que segue o
// trilho). Numa reta isso é idêntico a "atrás do jogador, olhando para a
// frente"; na curva o view vector é a corda entre esses dois pontos, que gira
// de forma contínua: começa a virar antes do jogador entrar na curva e não dá
// tranco nas junções reta/curva (onde a curvatura muda de uma vez). O heading
// não é suavizado à parte, então nenhuma suavização "briga" com a curva.
class ThirdPersonCamera {
public:
    ThirdPersonCamera();

    // Coloca a câmera direto no alvo, sem suavização (início/reinício da corrida).
    // ground_y: altura do chão sob o jogador (Game::GroundHeight()).
    // solids: caixas sólidas dos obstáculos (coordenadas de pista) de que a
    // câmera desvia de lado (veja CAMERA_SOLID_*); NULL = nenhuma.
    void Snap(const Track& track, float player_s, float player_x, bool in_tunnel,
              float ground_y = 0.0f, const std::vector<AABB>* solids = NULL);

    // Aproxima a câmera do alvo de forma suave, proporcional a dt.
    void Update(const Track& track, float player_s, float player_x, bool in_tunnel, float dt,
                float ground_y = 0.0f, const std::vector<AABB>* solids = NULL);

    // Deslocamento lateral atual (suavizado), no referencial da pista.
    float Lateral() const { return lateral_; }

    CameraPose Pose() const;

    // Recuo e altura atuais (suavizados). main.cpp usa Back() para saber se a
    // própria câmera (em s - Back()) já está dentro do túnel; o E2E confere
    // que a altura diminui dentro dele.
    float Back() const { return back_; }
    float Height() const { return height_; }

private:
    void ComputePose(const Track& track, float player_s);

    float lateral_;     // deslocamento lateral atual (suavizado)
    float height_;      // altura atual (suavizada)
    float back_;        // recuo atual (suavizado)
    float ground_;      // altura do chão sob o jogador (suavizada)
    CameraPose pose_;
};

// Parâmetros da câmera livre (Tarefa 5.1).
const float FREE_CAMERA_SPEED       = 10.0f;        // m/s
const float FREE_CAMERA_SENSITIVITY = 0.003f;       // rad por pixel do mouse
const float FREE_CAMERA_MAX_PITCH   = 1.55334303f;  // 89 graus, em rad
// Colisão da câmera livre: ela é uma esfera deste raio (m). Cobre os cantos do
// plano near (0.3 m à frente, ~0.42 m até o canto), então ela nunca "entra"
// numa parede a ponto de ver o lado de dentro.
const float FREE_CAMERA_RADIUS      = 0.5f;
// Maior passo (m) entre dois testes de colisão num mesmo Move: bem menor que
// a peça mais fina inflada pelo raio (muro de 0.24 m + 2 * 0.5 m), sem
// atravessar nada mesmo com dt grande.
const float FREE_CAMERA_COLLISION_STEP = 0.1f;

// Teste "esta posição (mundo) encosta em algo sólido?" usado por Move.
typedef std::function<bool(const glm::vec3&)> FreeCameraBlockedFn;

// Câmera livre ("fly"), ativada com C com o jogo pausado: o jogador percorre
// o cenário olhando para onde quiser. Guarda posição, yaw e pitch; o view
// vector sai de yaw/pitch com a mesma convenção de heading da pista
// (forward = (-sin yaw, 0, -cos yaw)), de modo que yaw = 0 olha para -Z do
// mundo. O "up" é sempre o Y do mundo (sem rolagem), então o pitch é limitado
// a +-89 graus para o view vector nunca ficar paralelo a ele (o que tornaria
// a base da câmera, em Matrix_Camera_View, degenerada).
class FreeCamera {
public:
    FreeCamera();

    // Começa onde estava a câmera em 3ª pessoa: mesma posição e mesma direção
    // do olhar (yaw/pitch derivados do view vector da pose).
    void StartAt(const CameraPose& from);

    // Gira o olhar. dx > 0 (mouse para a direita) olha para a direita;
    // dy > 0 (mouse para baixo) olha para baixo. Em pixels, sem dt (o delta
    // do mouse já é o deslocamento do quadro).
    void Look(float dx_pixels, float dy_pixels);

    // Move local_dir = (direita, cima, frente) no referencial da câmera, a
    // FREE_CAMERA_SPEED m/s. "Frente" inclui o pitch (a câmera voa para onde
    // olha) e "cima" é o Y do mundo. A direção é normalizada (a diagonal não
    // é mais rápida); vetor nulo ou dt <= 0 não move.
    void Move(glm::vec3 local_dir, float dt);

    // Idem com colisão: o deslocamento é feito em sub-passos de no máximo
    // FREE_CAMERA_COLLISION_STEP e, em cada um, eixo a eixo do mundo (x, z,
    // y); o eixo cujo passo levaria a câmera a uma posição bloqueada é
    // descartado e os outros continuam, então ela desliza ao longo de paredes
    // e do chão em vez de parar. Se a câmera JÁ está numa posição bloqueada
    // (ex.: posta ali por StartAt), anda livre até sair. blocked vazio = Move
    // sem colisão.
    void Move(glm::vec3 local_dir, float dt, const FreeCameraBlockedFn& blocked);

    CameraPose Pose() const;

private:
    glm::vec4 position_;
    float yaw_;    // rad, em torno de Y
    float pitch_;  // rad, positivo = olha para cima
};

#endif // _CAMERA_H
