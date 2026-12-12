#pragma once

struct Spring{
    float frequency, damping;
    Spring(float f, float d);
    float StepUnstable(float start, float end, float dt);
    float Step(float start, float end, float dt, float ft = 1.0f / 60.0f);
};