#include "Spring.hpp"

Spring::Spring(float f, float d)
{
    frequency = f;
    damping = d;
}

float Spring::Step(float start, float end, float dt)
{
    return start + (end - start) * dt;
}