#ifndef _SKELETON_H
#define _SKELETON_H

#include <string>
#include <vector>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

// Matemática do esqueleto (animação esquelética com skinning), sem OpenGL:
// poses (T/R/S por junta), clipes do glTF, mistura de poses e matrizes de pele.
// Tudo implementado por nós (quatérnio -> matriz, T·R·S); GLM só fornece tipos.

// Quatérnio na ordem do glTF: (x, y, z, w), com w a parte escalar.
struct Quat {
    float x, y, z, w;
};

// Transformação local de uma junta: translação, rotação e escala.
struct JointTRS {
    glm::vec3 t;
    Quat r;
    glm::vec3 s;
};

// Uma pose = uma JointTRS por junta (mesmo índice do Skeleton).
typedef std::vector<JointTRS> Pose;

struct Skeleton {
    std::vector<std::string> names;
    std::vector<int> parent;                 // parent[i] < i (pai sempre antes do filho); -1 = raiz
    std::vector<JointTRS> rest;              // pose de repouso (bind pose local)
    std::vector<glm::mat4> inverse_bind;     // inversa da matriz global de repouso de cada junta

    // Índice da junta com esse nome, ou -1 se não existe.
    int Find(const std::string& name) const;
};

// Um canal anima uma propriedade (translação, rotação ou escala) de uma junta.
// values[k] vale em times[k]: xyz para translação/escala, xyzw para rotação.
struct Channel {
    int joint;
    enum Path { TRANSLATION, ROTATION, SCALE } path;
    std::vector<float> times;
    std::vector<glm::vec4> values;
};

struct AnimationClip {
    std::string name;
    float duration;
    std::vector<Channel> channels;
};

// Interpolação esférica pelo caminho mais curto (inverte o sinal de b se
// dot < 0); cai para nlerp quando |dot| > 0.9995 (ângulo minúsculo).
Quat Slerp(const Quat& a, const Quat& b, float t);

// Matriz de rotação (column-major do GLM) de um quatérnio (normalizado antes).
glm::mat4 QuatToMatrix(const Quat& q);

// Matriz local da junta: T · R · S.
glm::mat4 JointLocalMatrix(const JointTRS& j);

// Pose de repouso do esqueleto.
Pose RestPose(const Skeleton& s);

// Amostra o clipe em t (limitado a [0, duration]) por interpolação linear
// (slerp na rotação) e sobrescreve em *inout só os canais do clipe.
void SampleClip(const AnimationClip& c, float t, Pose* inout);

// out = mistura de a e b: w = 0 dá a, w = 1 dá b (lerp em t/s, slerp em r).
void BlendPoses(const Pose& a, const Pose& b, float w, Pose* out);

// Como BlendPoses, mas só nas juntas de `joints`; as demais ficam como em a.
void BlendJoints(const Pose& a, const Pose& b, float w, const std::vector<int>& joints, Pose* out);

// Matriz global (espaço do modelo) de cada junta: global[i] = global[pai] · local[i].
void GlobalMatrices(const Skeleton& s, const Pose& p, std::vector<glm::mat4>* out);

// Matrizes de pele: out[i] = global[i] · inverse_bind[i].
void SkinMatrices(const Skeleton& s, const std::vector<glm::mat4>& global, std::vector<glm::mat4>* out);

// Gira a junta em torno de um eixo dado no ESPAÇO DO MODELO (não no da junta):
//   r_local <- inv(q_pai_global) · q(eixo, ângulo) · q_pai_global · r_local
// `global` são as matrizes globais da pose atual (de GlobalMatrices).
void RotateJointInModelSpace(const Skeleton& s, const std::vector<glm::mat4>& global, Pose* p,
                             int joint, const glm::vec3& axis_model, float angle);

#endif // _SKELETON_H
