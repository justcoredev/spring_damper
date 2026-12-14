#pragma once

#include <raylib.h>
#include <cstddef>

class Trail{
public:
    static const int MAX_POINTS = 200;
    int head    = 0;
    int count   = 0;

    Vector2 points[MAX_POINTS] {};

    Trail(float samplingTime, float vanishingSpeed, Color color) : samplingTime(samplingTime), vanishingSpeed(vanishingSpeed), color(color) {}
    void Update(Vector2 position);
    
private:
    // always initialize class members before use.
    // using an uninitialized member can give silent undefined behavior that's really hard to track...
    float samplingTimeElapsed = 0;
    float samplingTime;
    float vanishingSpeed;
    Color color;
};