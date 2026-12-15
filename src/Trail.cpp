#include "trail.h"

void Trail::Update(Vector2 position)
{
    float dt = GetFrameTime();
    const int oldest = (head - count + MAX_POINTS) % MAX_POINTS;

    // Draw points
    for (int i = 1; i < count; i++)
    {
        int a = (oldest + i - 1) % MAX_POINTS;
        int b = (oldest + i) % MAX_POINTS;

        DrawLine(
            points[a].x, points[a].y,
            points[b].x, points[b].y,
            color
        );
    }

    // Move points
    for (int i = 0; i < count; i++)
    {
        int j = (oldest + i) % MAX_POINTS;
        points[j].x -= vanishingSpeed * dt;
    }

    // Manage points

    samplingTimeElapsed += dt;

    if (samplingTimeElapsed >= samplingTime)
    {
        samplingTimeElapsed = 0;

        points[head] = position;
        head = (head + 1) % MAX_POINTS;

        if (count < MAX_POINTS)
            count++;
    }
}