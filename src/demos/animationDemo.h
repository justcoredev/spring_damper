#pragma once

#include <memory>
#include <vector>

#include "demo.h"
#include "../dampers.h"
#include "shapes/box.h"
#include "shapes/circle.h"

class AnimationDemo : public Demo{
public:
    AnimationDemo() : Demo()
    {
        shapes.push_back(std::make_unique<Box>(Vector2{320.0f, 260.0f}, 32.0f, 32.0f));
        shapes.push_back(std::make_unique<Circle>(Vector2{440.0f, 260.0f}, 16.0f));
        for (int i = 0; i < 6; ++i)
        {
            AddRandomShape();
        }
    }

    float impulseScale = 10.0f;
    float followerDamping = 8.0f;
    float followerStiffness = 72.6f;
    Spring followerSpringX {followerDamping, followerStiffness};
    Spring followerSpringY {followerDamping, followerStiffness};
    Vector2 followerPos {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT * 0.6f};
    Vector2 followerTarget {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT * 0.6f};

    void Update() override
    {
        float dt = GetFrameTime();
        Vector2 mouse = GetMousePosition();
        bool leftClick = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        bool rightClick = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        {
            followerTarget = mouse;
        }

        if (leftClick)
        {
            for (auto shape = shapes.rbegin(); shape != shapes.rend(); ++shape)
            {
                if ((*shape)->Contains(mouse))
                {
                    (*shape)->AddRandomVelocity(impulseScale);
                    break;
                }
            }
        }
        else if (rightClick)
        {
            AddRandomShape();
        }

        for (const auto& shape : shapes)
        {
            shape->Update(dt);
        }

        const char* note =
            "LMB - apply an impulse to a shape.\n"
            "RMB - spawn a random shape.\n"
            "Red - spring-driven mouse follower.\n"
            "Springs aren't just for physics simulations!\n"
            "They can add responsive, fluid motion to UI elements, animations\n"
            "and other gameplay interactions, making things feel more polished.\n";

        DrawTextBlock(SELECTION_MENU_WIDTH, 5, note);
        DrawSlider({WINDOW_WIDTH - 200, 85 + 16, 160, 16}, "Impulse scale", TextFormat("%.1f", impulseScale), &impulseScale, 0.1f, 20.0f);
        DrawSlider({WINDOW_WIDTH - 200, 101 + 16, 160, 16}, "Follower damping", TextFormat("%.1f", followerDamping), &followerDamping, 0.0f, 30.0f);
        DrawSlider({WINDOW_WIDTH - 200, 117 + 16, 160, 16}, "Follower stiffness", TextFormat("%.1f", followerStiffness), &followerStiffness, 1.0f, 120.0f);

        followerSpringX.damping = followerDamping;
        followerSpringY.damping = followerDamping;
        followerSpringX.stiffness = followerStiffness;
        followerSpringY.stiffness = followerStiffness;

        followerPos.x = followerSpringX.Step(followerPos.x, followerTarget.x, dt);
        followerPos.y = followerSpringY.Step(followerPos.y, followerTarget.y, dt);

        for (const auto& shape : shapes)
        {
            shape->Draw();
        }

        DrawCircleV(followerPos, 6.0f, COLOR_RED);
    }

private:
    std::vector<std::unique_ptr<Shape>> shapes;

    void AddRandomShape()
    {
        Vector2 pos = {
            static_cast<float>(GetRandomValue(20, WINDOW_WIDTH - 20)),
            static_cast<float>(GetRandomValue(140, WINDOW_HEIGHT - 20))
        };

        if (GetRandomValue(0, 1) == 0)
        {
            float width = static_cast<float>(GetRandomValue(24, 40));
            float height = static_cast<float>(GetRandomValue(24, 40));
            shapes.push_back(std::make_unique<Box>(pos, width, height));
        }
        else
        {
            float radius = static_cast<float>(GetRandomValue(12, 20));
            shapes.push_back(std::make_unique<Circle>(pos, radius));
        }
    }
};
