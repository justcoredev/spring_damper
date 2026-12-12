#pragma once

class Damper{
public:
    static float LinearUnstable (float start, float end, float damping, float dt);
    static float LinearExact    (float start, float end, float damping, float dt, float ft = 1.0f / 60.0f);
    static float SpringUnstable (float start, float end, float damping, float frequency, float dt);
};