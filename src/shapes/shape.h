#pragma once

#include <raylib.h>

class Shape
{
public:
    Vector2 pos;

    explicit Shape(Vector2 pos) : pos(pos) {}
    virtual ~Shape() = default;

    virtual void Update(float dt) = 0;
    virtual void Draw() const = 0;
    virtual bool Contains(Vector2 point) const = 0;
    virtual void AddRandomVelocity(float scale) = 0;

protected:
    void UpdateRandomMovement(float dt)
    {
        if (driftTimer <= 0.0f)
        {
            driftVelocity = {
                static_cast<float>(GetRandomValue(-30, 30)) / 10.0f,
                static_cast<float>(GetRandomValue(-30, 30)) / 10.0f
            };
            driftTimer = static_cast<float>(GetRandomValue(20, 50)) / 10.0f;
        }

        driftTimer -= dt;
        pos.x += driftVelocity.x * dt;
        pos.y += driftVelocity.y * dt;

        constexpr float wrapOffset = 32.0f;
        if (pos.x < -wrapOffset) pos.x = GetScreenWidth() + wrapOffset;
        else if (pos.x > GetScreenWidth() + wrapOffset) pos.x = -wrapOffset;

        if (pos.y < -wrapOffset) pos.y = GetScreenHeight() + wrapOffset;
        else if (pos.y > GetScreenHeight() + wrapOffset) pos.y = -wrapOffset;
    }

    static float RandomVelocity(float scale, float currentVelocity)
    {
        float direction = currentVelocity < 0.0f ? -1.0f : 1.0f;
        return direction * static_cast<float>(GetRandomValue(800, 1000)) * scale / 1000.0f;
    }

private:
    Vector2 driftVelocity = {0.0f, 0.0f};
    float driftTimer = 0.0f;
};
