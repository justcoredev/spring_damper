#pragma once

#include <cmath>
#include <stdlib.h>
#include <time.h>

class Terrain{
public:
    int seed;   

    Terrain()
    {
        srand(time(NULL));
        seed = rand() % 10000;
    }

    float Sample(float x, float time, float speed)
    {
        float a = (x * 0.025f - time * speed * 2.0f + seed) * 0.5f;
        return (sinf(a) + sinf(a * 0.5f)) * 0.5f;
    }    
};