#pragma once

#include <raylib.h>
#include <cstddef>

class Trail{
public:
    static const int MAX_POINTS = 200;
    Vector2 points[MAX_POINTS] {};
    int head = 0;
    int count = 0;
    Trail(float samplingTime, float vanishingSpeed, Color color) : samplingTime(samplingTime), vanishingSpeed(vanishingSpeed), color(color) {}
    void Update(Vector2 position);
private:
    float samplingTime, samplingTimeElapsed, vanishingSpeed;
    Color color;
};