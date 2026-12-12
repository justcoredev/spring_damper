#include "Spring.hpp"

#include <cmath>

Spring::Spring(float f, float d)
{
    frequency = f;
    damping = d;
}

float Spring::StepUnstable(float start, float end, float dt)
{
    return start + (end - start) * damping * dt;
}

float Spring::Step(float start, float end, float dt, float ft)
{
    float t = 1.0f - powf(1.0f / (1.0f - damping * ft), -dt / ft);
    return start + (end - start) * t;
}