#pragma once

#include "shape.h"
#include "../dampers.h"

class Circle : public Shape
{
public:
    Circle(Vector2 pos, float radius)
        : Shape(pos), radius(radius), scale(1.0f, 120.0f) {}

    void Update(float dt) override
    {
        UpdateRandomMovement(dt);
        scaleValue = scale.Step(scaleValue, 1.0f, dt);
    }

    void Draw() const override
    {
        DrawCircleLinesV(pos, radius * scaleValue, COLOR_GREEN);
    }

    bool Contains(Vector2 point) const override
    {
        float dx = point.x - pos.x;
        float dy = point.y - pos.y;
        float scaledRadius = radius * scaleValue;
        return dx * dx + dy * dy <= scaledRadius * scaledRadius;
    }

    void AddRandomVelocity(float scale) override
    {
        this->scale.AddVelocity(RandomVelocity(scale, this->scale.GetVelocity()));
    }

private:
    float radius;
    Spring scale;
    float scaleValue = 1.0f;
};
