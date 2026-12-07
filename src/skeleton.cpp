#include "skeleton.h"

#include <algorithm>
#include <cmath>

// Não incluir matrices.h aqui: ele define funções não-inline no header e só o
// main.cpp pode incluí-lo. As matrizes são montadas por funções próprias.

namespace {

Quat Normalized(const Quat& q)
{
    float n = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    if (n < 1e-12f) {
        Quat id = {0.f, 0.f, 0.f, 1.f};
        return id;
    }
    Quat r = {q.x / n, q.y / n, q.z / n, q.w / n};
    return r;
}

// Produto de Hamilton a·b (aplica b e depois a).
Quat Mul(const Quat& a, const Quat& b)
{
    Quat r = {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
    return r;
}

Quat Conjugate(const Quat& q)
{
    Quat r = {-q.x, -q.y, -q.z, q.w};
    return r;
}

glm::vec3 Lerp3(const glm::vec3& a, const glm::vec3& b, float w)
{
    return a + (b - a) * w;
}

JointTRS BlendJoint(const JointTRS& a, const JointTRS& b, float w)
{
    JointTRS r;
    r.t = Lerp3(a.t, b.t, w);
    r.r = Slerp(a.r, b.r, w);
    r.s = Lerp3(a.s, b.s, w);
    return r;
}

// Índice k tal que times[k] <= t < times[k+1] (busca binária); t já dentro de
// [times.front(), times.back()].
size_t SegmentIndex(const std::vector<float>& times, float t)
{
    size_t k = std::upper_bound(times.begin(), times.end(), t) - times.begin();
    return k == 0 ? 0 : k - 1;
}

} // namespace

int Skeleton::Find(const std::string& name) const
{
    for (size_t i = 0; i < names.size(); ++i)
        if (names[i] == name) return (int)i;
    return -1;
}

Quat Slerp(const Quat& a, const Quat& b, float t)
{
    float dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Quat bb = b;
    if (dot < 0.0f) {                         // caminho mais curto: usa -b
        bb.x = -bb.x; bb.y = -bb.y; bb.z = -bb.z; bb.w = -bb.w;
        dot = -dot;
    }
    float ka, kb;
    if (dot > 0.9995f) {                      // quase iguais: nlerp
        ka = 1.0f - t;
        kb = t;
    } else {
        float theta = std::acos(dot);
        float sin_theta = std::sin(theta);
        ka = std::sin((1.0f - t) * theta) / sin_theta;
        kb = std::sin(t * theta) / sin_theta;
    }
    Quat r = {ka * a.x + kb * bb.x, ka * a.y + kb * bb.y, ka * a.z + kb * bb.z, ka * a.w + kb * bb.w};
    return Normalized(r);
}

glm::mat4 QuatToMatrix(const Quat& q0)
{
    Quat q = Normalized(q0);
    float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
    glm::mat4 m(1.0f);                        // m[coluna][linha]
    m[0][0] = 1.0f - 2.0f * (yy + zz); m[0][1] = 2.0f * (xy + wz);        m[0][2] = 2.0f * (xz - wy);
    m[1][0] = 2.0f * (xy - wz);        m[1][1] = 1.0f - 2.0f * (xx + zz); m[1][2] = 2.0f * (yz + wx);
    m[2][0] = 2.0f * (xz + wy);        m[2][1] = 2.0f * (yz - wx);        m[2][2] = 1.0f - 2.0f * (xx + yy);
    return m;
}

glm::mat4 JointLocalMatrix(const JointTRS& j)
{
    // T · R · S: as colunas da rotação ganham a escala; a translação vai na 4ª coluna.
    glm::mat4 m = QuatToMatrix(j.r);
    m[0] *= j.s.x;
    m[1] *= j.s.y;
    m[2] *= j.s.z;
    m[3] = glm::vec4(j.t.x, j.t.y, j.t.z, 1.0f);
    return m;
}

Pose RestPose(const Skeleton& s)
{
    return s.rest;
}

void SampleClip(const AnimationClip& c, float t, Pose* inout)
{
    if (!(t > 0.0f)) t = 0.0f;                // também cobre NaN
    if (t > c.duration) t = c.duration;
    for (size_t ci = 0; ci < c.channels.size(); ++ci) {
        const Channel& ch = c.channels[ci];
        if (ch.times.empty() || ch.values.size() != ch.times.size()) continue;
        if (ch.joint < 0 || ch.joint >= (int)inout->size()) continue;

        glm::vec4 v;
        if (t <= ch.times.front()) {
            v = ch.values.front();
        } else if (t >= ch.times.back()) {
            v = ch.values.back();
        } else {
            size_t k = SegmentIndex(ch.times, t);
            float span = ch.times[k + 1] - ch.times[k];
            float w = span > 0.0f ? (t - ch.times[k]) / span : 0.0f;
            const glm::vec4& v0 = ch.values[k];
            const glm::vec4& v1 = ch.values[k + 1];
            if (ch.path == Channel::ROTATION) {
                Quat q = Slerp(Quat{v0.x, v0.y, v0.z, v0.w}, Quat{v1.x, v1.y, v1.z, v1.w}, w);
                v = glm::vec4(q.x, q.y, q.z, q.w);
            } else {
                v = v0 + (v1 - v0) * w;
            }
        }

        JointTRS& j = (*inout)[ch.joint];
        if (ch.path == Channel::TRANSLATION)    j.t = glm::vec3(v.x, v.y, v.z);
        else if (ch.path == Channel::SCALE)     j.s = glm::vec3(v.x, v.y, v.z);
        else                                    j.r = Quat{v.x, v.y, v.z, v.w};
    }
}

void BlendPoses(const Pose& a, const Pose& b, float w, Pose* out)
{
    size_t n = std::min(a.size(), b.size());
    Pose r(n);
    for (size_t i = 0; i < n; ++i) r[i] = BlendJoint(a[i], b[i], w);
    *out = r;
}

void BlendJoints(const Pose& a, const Pose& b, float w, const std::vector<int>& joints, Pose* out)
{
    Pose r = a;
    for (size_t k = 0; k < joints.size(); ++k) {
        int i = joints[k];
        if (i >= 0 && i < (int)a.size() && i < (int)b.size()) r[i] = BlendJoint(a[i], b[i], w);
    }
    *out = r;
}

void GlobalMatrices(const Skeleton& s, const Pose& p, std::vector<glm::mat4>* out)
{
    size_t n = s.parent.size();
    std::vector<glm::mat4> g(n);
    for (size_t i = 0; i < n; ++i) {
        glm::mat4 local = JointLocalMatrix(p[i]);
        g[i] = s.parent[i] < 0 ? local : g[s.parent[i]] * local;   // pai < filho: já calculado
    }
    *out = g;
}

void SkinMatrices(const Skeleton& s, const std::vector<glm::mat4>& global, std::vector<glm::mat4>* out)
{
    size_t n = global.size();
    std::vector<glm::mat4> r(n);
    for (size_t i = 0; i < n; ++i) r[i] = global[i] * s.inverse_bind[i];
    *out = r;
}

void RotateJointInModelSpace(const Skeleton& s, const std::vector<glm::mat4>& global, Pose* p,
                             int joint, const glm::vec3& axis_model, float angle)
{
    float len = std::sqrt(axis_model.x * axis_model.x + axis_model.y * axis_model.y + axis_model.z * axis_model.z);
    if (len < 1e-12f) return;
    float h = 0.5f * angle;
    float sh = std::sin(h) / len;
    Quat q = {axis_model.x * sh, axis_model.y * sh, axis_model.z * sh, std::cos(h)};

    // Rotação global do pai (a parte de rotação de global[pai], sem escala): a
    // matriz é convertida de volta para quatérnio.
    Quat qp = {0.f, 0.f, 0.f, 1.f};
    int par = s.parent[joint];
    if (par >= 0) {
        glm::mat4 m = global[par];
        glm::vec3 c0(m[0][0], m[0][1], m[0][2]), c1(m[1][0], m[1][1], m[1][2]), c2(m[2][0], m[2][1], m[2][2]);
        float l0 = std::sqrt(c0.x * c0.x + c0.y * c0.y + c0.z * c0.z);
        float l1 = std::sqrt(c1.x * c1.x + c1.y * c1.y + c1.z * c1.z);
        float l2 = std::sqrt(c2.x * c2.x + c2.y * c2.y + c2.z * c2.z);
        if (l0 > 1e-12f) c0 /= l0;
        if (l1 > 1e-12f) c1 /= l1;
        if (l2 > 1e-12f) c2 /= l2;
        // R = [c0 c1 c2] (colunas); R[linha][coluna] = c_coluna[linha]
        float r00 = c0.x, r10 = c0.y, r20 = c0.z;
        float r01 = c1.x, r11 = c1.y, r21 = c1.z;
        float r02 = c2.x, r12 = c2.y, r22 = c2.z;
        float tr = r00 + r11 + r22;
        if (tr > 0.0f) {
            float k = std::sqrt(tr + 1.0f) * 2.0f;
            qp.w = 0.25f * k;
            qp.x = (r21 - r12) / k;
            qp.y = (r02 - r20) / k;
            qp.z = (r10 - r01) / k;
        } else if (r00 > r11 && r00 > r22) {
            float k = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;
            qp.w = (r21 - r12) / k;
            qp.x = 0.25f * k;
            qp.y = (r01 + r10) / k;
            qp.z = (r02 + r20) / k;
        } else if (r11 > r22) {
            float k = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;
            qp.w = (r02 - r20) / k;
            qp.x = (r01 + r10) / k;
            qp.y = 0.25f * k;
            qp.z = (r12 + r21) / k;
        } else {
            float k = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;
            qp.w = (r10 - r01) / k;
            qp.x = (r02 + r20) / k;
            qp.y = (r12 + r21) / k;
            qp.z = 0.25f * k;
        }
        qp = Normalized(qp);
    }

    JointTRS& j = (*p)[joint];
    j.r = Normalized(Mul(Conjugate(qp), Mul(q, Mul(qp, j.r))));
}
