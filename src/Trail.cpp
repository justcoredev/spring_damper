#include "Trail.h"

void Trail::Update(Vector2 position)
{
    float dt = GetFrameTime();

    // Draw points

    for (int i = head; i > 0; i--)
    {
        int j = i + MAX_POINTS;
        DrawLine(points[j].x, points[j].y, points[j - 1].x, points[j - 1].y, color);
    }

    // Move points

    for (int i = head; i >= 0; i--)
    {
        int j = i + MAX_POINTS;
        points[j].x -= vanishingSpeed * dt;
    }

    // Manage points

    samplingTimeElapsed += dt;

    if (samplingTimeElapsed >= samplingTime){
        samplingTimeElapsed = 0;
        points[head] = position;
        head = (head++) % MAX_POINTS;
        if (count < MAX_POINTS) count++;
    }
}