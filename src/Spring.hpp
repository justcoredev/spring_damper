#pragma once

struct Spring{
    float frequency, damping;
    Spring(float f, float d);
    float Step(float start, float end, float dt);
};