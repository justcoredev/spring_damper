#pragma once

#include "demo.h"
#include "dampers.h"
#include "trail.h"

class SpringDemo : public Demo{
public:
    SpringDemo() : Demo() {}

    Vector2 targetPos   = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};
    Vector2 damperPos      = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};
    Vector2 springPos   = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};

    float damping = 8.0f;
    float stiffness = 72.6f;
    float t = 0.0f;
    ExactDamper damper {8.0f};
    Spring spring {damping, stiffness};
    Trail damperTrail = Trail(0.01f, 100.0f, COLOR_BLUE);
    Trail springTrail = Trail(0.01f, 100.0f, COLOR_GREEN);

    void Update() override
    {
        float dt = GetFrameTime();
        t += dt;

        targetPos.y = WINDOW_HEIGHT / 2.0f + roundf(sinf(t * 2.0f)) * 72.0f + 64;

        damperPos.y = damper.Step(damperPos.y, targetPos.y, dt);
        springPos.y = spring.Step(springPos.y, targetPos.y, dt);

        DrawCircleLinesV(targetPos, 6, COLOR_RED);
        DrawCircleLinesV(damperPos, 6, COLOR_BLUE);
        DrawCircleLinesV(springPos, 8, COLOR_GREEN);

        damperTrail.Update(damperPos);
        springTrail.Update(springPos);

        const char* note =
            "Blue  - exponential damper.\n"
            "Green - spring damper.\n"
            "Red   - moving target.\n"
            "Exponential damper adjusts position directly, without maintaining velocity.\n"
            "Spring damper evolves both position and velocity, producing smoother motion\n"
            "with physically meaningful spring-like behavior.\n"; // P.S. I really like springs. Please hire me to work on vehicle physics. 

        DrawTextBlock(SELECTION_MENU_WIDTH, 5, note);

        DrawSlider({SELECTION_MENU_WIDTH, 106, 100, 16}, "Damping", TextFormat("%.2f", damping), &damping, 0.0f, 30.0f);
        spring.damping = damping;

        DrawSlider({SELECTION_MENU_WIDTH, 106 + 16, 100, 16}, "Stiffness", TextFormat("%.1f", stiffness), &stiffness, 0.0f, 100.0f);
        spring.stiffness = stiffness;
    }
};
