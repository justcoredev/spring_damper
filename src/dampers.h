#pragma once

#include <cmath>

class LinearDamper{
public:
    float damping;
    LinearDamper(float damping) : damping(damping) {}

    float Step(float start, float end, float dt)
    {
        return start + (end - start) * damping * dt;
    }
};

class ExponentialDamper{
public:
    float halflife;
    ExponentialDamper(float halflife) : halflife(halflife) {}

    float Step(float start, float end, float dt, float ft = 1.0f / 60.0f)
    {
        float t = 1.0f - powf(1.0f / (1.0f - halflife * ft), -dt / ft);
        return start + (end - start) * t;
    }
};

class LinearSpringDamper{
public:
    float damping;
    float frequency;
    LinearSpringDamper(float damping, float frequency) : damping(damping), frequency(frequency) {}

    float Step(float start, float end, float damping, float frequency, float dt)
    {
        velocity = velocity + (damping * dt - velocity) * frequency * dt;
        return start + (end - start) * velocity * dt;
    }

private:
    float velocity;
};