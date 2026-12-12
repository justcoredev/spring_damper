#pragma once

#include <raylib.h>
#include <cstddef>

class Trail{
public:
    static const std::size_t MAX_POINTS = 100;
    Vector2 points[MAX_POINTS] {};
    std::size_t head = 0;
    std::size_t count = 0;
    Trail(float samplingTime, float vanishingSpeed, Color color) : samplingTime(samplingTime), vanishingSpeed(vanishingSpeed), color(color) {}
    void Update(Vector2 position);
private:
    float samplingTime, samplingTimeElapsed, vanishingSpeed;
    Color color;
};