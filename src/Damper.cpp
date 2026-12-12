#include "Damper.h"

#include <cmath>

float Damper::LinearUnstable(float start, float end, float damping, float dt)
{
    return start + (end - start) * damping * dt;
}

float Damper::LinearExact(float start, float end, float damping, float dt, float ft)
{
    float t = 1.0f - powf(1.0f / (1.0f - damping * ft), -dt / ft);
    return start + (end - start) * t;
}

float Damper::SpringUnstable(float start, float end, float damping, float frequency, float dt)
{
    static float v = 0;
    v = v + (damping * dt - v) * frequency * dt;
    return start + (end - start) * v * dt;
}