#pragma once

#include "shape.h"
#include "../dampers.h"

class Box : public Shape
{
public:
    Box(Vector2 pos, float width, float height)
        : Shape(pos), width(width), height(height), scaleX(1.0f, 120.0f), scaleY(1.0f, 120.0f) {}

    void Update(float dt) override
    {
        UpdateRandomMovement(dt);
        scaleXValue = scaleX.Step(scaleXValue, 1.0f, dt);
        scaleYValue = scaleY.Step(scaleYValue, 1.0f, dt);
    }

    void Draw() const override
    {
        DrawRectangleLinesEx({pos.x - width * scaleXValue * 0.5f, pos.y - height * scaleYValue * 0.5f, width * scaleXValue, height * scaleYValue}, 1.0f, COLOR_GREEN);
    }

    bool Contains(Vector2 point) const override
    {
        float halfWidth = width * scaleXValue * 0.5f;
        float halfHeight = height * scaleYValue * 0.5f;
        return point.x >= pos.x - halfWidth && point.x <= pos.x + halfWidth
            && point.y >= pos.y - halfHeight && point.y <= pos.y + halfHeight;
    }

    void AddRandomVelocity(float scale) override
    {
        scaleX.AddVelocity(RandomVelocity(scale, scaleX.GetVelocity()));
        scaleY.AddVelocity(RandomVelocity(scale, scaleY.GetVelocity()));
    }

private:
    float width;
    float height;
    Spring scaleX;
    Spring scaleY;
    float scaleXValue = 1.0f;
    float scaleYValue = 1.0f;
};
