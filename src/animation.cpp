// Estado das animações do jogador: fase do pulo e inclinação do desvio (veja
// include/animation.h).

#include "animation.h"

#include <algorithm>
#include <cmath>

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
