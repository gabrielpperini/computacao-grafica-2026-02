// Ciclo de corrida por quadros-chave (veja include/animation.h).

#include "animation.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>

namespace
{
const float TWO_PI = 6.28318531f;

// b ajustado por múltiplos de 2*pi para ficar a menos de pi de a.
float NearestAngle(float a, float b)
{
    return b - TWO_PI * std::floor((b - a) / TWO_PI + 0.5f);
}

// Próxima linha que não é vazia nem comentário.
bool NextDataLine(std::istream& in, std::string* line)
{
    while (std::getline(in, *line))
    {
        size_t i = line->find_first_not_of(" \t\r");
        if (i != std::string::npos && (*line)[i] != '#')
            return true;
    }
    return false;
}
} // namespace

bool RunCycle::Parse(std::istream& in, std::string* error)
{
    *this = RunCycle();
    std::string line, tag;
    int frames = 0, parts = 0;
    bool has_dz = false;
    if (!NextDataLine(in, &line))
    {
        *error = "arquivo vazio";
        return false;
    }
    {
        std::istringstream header(line);
        if (!(header >> tag >> frames >> parts) || (tag != "run_cycle" && tag != "clip")
            || frames < 2 || parts < 1)
        {
            *error = "cabecalho invalido (esperado: run_cycle|clip <quadros> <partes> [dz])";
            return false;
        }
        std::string extra;
        if (header >> extra)
        {
            if (extra != "dz")
            {
                *error = "cabecalho invalido: depois das partes so pode vir \"dz\"";
                return false;
            }
            has_dz = true;
        }
    }
    std::vector<std::string> names;
    if (!NextDataLine(in, &line))
    {
        *error = "faltam os nomes das partes";
        return false;
    }
    {
        std::istringstream ns(line);
        std::string n;
        while (ns >> n)
            names.push_back(n);
        if ((int)names.size() != parts)
        {
            *error = "numero de nomes diferente do numero de partes";
            return false;
        }
    }
    std::vector<float> hip(frames), hip_z(frames, 0.0f);
    std::vector<JointAngles> angles(frames * parts);
    for (int f = 0; f < frames; ++f)
    {
        if (!NextDataLine(in, &line))
        {
            *error = "faltam quadros";
            return false;
        }
        std::istringstream vs(line);
        if (!(vs >> hip[f]))
        {
            *error = "quadro sem a altura do quadril";
            return false;
        }
        if (has_dz && !(vs >> hip_z[f]))
        {
            *error = "quadro sem o dz do quadril";
            return false;
        }
        for (int p = 0; p < parts; ++p)
        {
            JointAngles& a = angles[f * parts + p];
            if (!(vs >> a.x >> a.y >> a.z))
            {
                *error = "quadro com angulos faltando";
                return false;
            }
        }
    }
    frames_ = frames;
    parts_ = parts;
    names_.swap(names);
    has_dz_ = has_dz;
    hip_dy_.swap(hip);
    hip_dz_.swap(hip_z);
    angles_.swap(angles);
    return true;
}

bool RunCycle::LoadFile(const std::string& path, std::string* error)
{
    std::ifstream in(path.c_str());
    if (!in)
    {
        *this = RunCycle();
        *error = "nao foi possivel abrir " + path;
        return false;
    }
    if (!Parse(in, error))
    {
        *error = path + ": " + *error;
        return false;
    }
    return true;
}

int RunCycle::FindPart(const std::string& name) const
{
    for (int i = 0; i < parts_; ++i)
        if (names_[i] == name)
            return i;
    return -1;
}

void RunCycle::SampleClamped(float t, std::vector<JointAngles>* out, float* hip_dy, float* hip_dz) const
{
    out->assign(parts_, JointAngles{0.0f, 0.0f, 0.0f});
    if (hip_dy != NULL)
        *hip_dy = 0.0f;
    if (hip_dz != NULL)
        *hip_dz = 0.0f;
    if (frames_ == 0)
        return;
    if (!(t > 0.0f))  // também NaN
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    const float pos = t * (float)(frames_ - 1);
    int k0 = (int)std::floor(pos);
    if (k0 > frames_ - 2)
        k0 = frames_ - 2;
    const float f = pos - (float)k0;
    for (int p = 0; p < parts_; ++p)
        (*out)[p] = MixAngles(angles_[k0 * parts_ + p], angles_[(k0 + 1) * parts_ + p], f);
    if (hip_dy != NULL)
        *hip_dy = hip_dy_[k0] + (hip_dy_[k0 + 1] - hip_dy_[k0]) * f;
    if (hip_dz != NULL)
        *hip_dz = hip_dz_[k0] + (hip_dz_[k0 + 1] - hip_dz_[k0]) * f;
}

void RunCycle::Sample(float cycles, std::vector<JointAngles>* out, float* hip_dy) const
{
    out->assign(parts_, JointAngles{0.0f, 0.0f, 0.0f});
    if (hip_dy != NULL)
        *hip_dy = 0.0f;
    if (frames_ == 0 || !std::isfinite(cycles))
        return;
    const float frac = cycles - std::floor(cycles);  // [0, 1)
    const float pos = frac * frames_;
    int k0 = (int)std::floor(pos);
    if (k0 >= frames_)
        k0 = frames_ - 1;
    const int k1 = (k0 + 1) % frames_;
    const float t = pos - (float)k0;
    for (int p = 0; p < parts_; ++p)
    {
        const JointAngles& a = angles_[k0 * parts_ + p];
        const JointAngles& b = angles_[k1 * parts_ + p];
        JointAngles& o = (*out)[p];
        o.x = a.x + (NearestAngle(a.x, b.x) - a.x) * t;
        o.y = a.y + (NearestAngle(a.y, b.y) - a.y) * t;
        o.z = a.z + (NearestAngle(a.z, b.z) - a.z) * t;
    }
    if (hip_dy != NULL)
        *hip_dy = hip_dy_[k0] + (hip_dy_[k1] - hip_dy_[k0]) * t;
}

JointAngles MixAngles(const JointAngles& a, const JointAngles& b, float t)
{
    JointAngles o;
    o.x = a.x + (NearestAngle(a.x, b.x) - a.x) * t;
    o.y = a.y + (NearestAngle(a.y, b.y) - a.y) * t;
    o.z = a.z + (NearestAngle(a.z, b.z) - a.z) * t;
    return o;
}

float JumpAirPhase(float vy, float v0)
{
    if (!(v0 > 0.0f) || !std::isfinite(vy))
        return 0.5f;
    const float u = (v0 - vy) / (2.0f * v0);
    return u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
}

void LaneAnim::Step(float x, float target_x, float dt)
{
    const float diff = target_x - x;
    const float target = diff > 1e-4f ? 1.0f : (diff < -1e-4f ? -1.0f : 0.0f);
    const float step = LANE_LEAN_RATE * (dt > 0.0f ? dt : 0.0f);
    if (lean < target)
        lean = std::min(target, lean + step);
    else if (lean > target)
        lean = std::max(target, lean - step);
}

void JumpAnim::Step(bool grounded, float vy, float dt, float jump_velocity, float land_duration)
{
    if (!grounded)
    {
        if (!airborne)
        {
            // Saiu do chão neste quadro: pulando (vy > 0) ou caindo de um apoio.
            airborne = true;
            v0 = vy > 0.0f ? vy : jump_velocity;
            start_u = JumpAirPhase(vy, v0);
            u = start_u;
            land_time = -1.0f;
            return;
        }
        const float target = JumpAirPhase(vy, v0);
        if (target > u)
            u = std::min(target, u + JUMP_PHASE_MAX_RATE * dt);
        return;
    }
    if (airborne)
    {
        airborne = false;
        land_time = 0.0f;
        land_from_u = u;
        return;
    }
    if (land_time >= 0.0f)
    {
        land_time += dt;
        if (land_time >= land_duration)
            land_time = -1.0f;
    }
}
