#pragma once

#include "demo.h"
#include "dampers.h"
#include "trail.h"

class DampingDemo : public Demo{
public:
    DampingDemo() : Demo() {}

    Vector2 targetPos   = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};
    Vector2 linearPos   = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};
    Vector2 expPos      = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + 64};

    float damping                   = 1.0f;
    float targetFps                 = 60.0f;
    float t                         = 0.0f;
    UnstableDamper linearDamper     = (damping);
    ExactDamper expDamper           = (damping);
    Trail linearTrail               = Trail(0.01f, 100.0f, COLOR_BLUE);
    Trail expTrail                  = Trail(0.01f, 100.0f, COLOR_GREEN);

    void Update() override
    {
        float dt = GetFrameTime();
        t += dt;

        targetPos = {WINDOW_WIDTH * 0.75f, WINDOW_HEIGHT / 2.0f + sinf(t * 4.0f) * 64.0f + 64};
        
        linearPos.y = linearDamper.Step(linearPos.y, targetPos.y, dt);
        expPos.y = expDamper.Step(expPos.y, targetPos.y, dt);

        DrawCircleLinesV(targetPos, 6, COLOR_RED);
        DrawCircleLinesV(linearPos, 6, COLOR_BLUE);
        DrawCircleLinesV(expPos, 8, COLOR_GREEN);

        linearTrail.Update(linearPos);
        expTrail.Update(expPos);

        const char* note =
            "Blue  - linear damper (t = damping * dt).\n"
            "Green - exponential damper ( t = 1 - 1 / (1 - damping * ft) ^ (-dt / ft) ).\n"
            "Red   - moving target.\n"
            "Linear damper overshoots when damping * dt > 1.\n"
            "Increase damping and lower the target FPS to expose the instability.\n";

        DrawTextBlock(SELECTION_MENU_WIDTH, 5, note);

        DrawSlider({SELECTION_MENU_WIDTH, 90, 100, 16}, "Damping", TextFormat("%.2f", damping), &damping, 0.0f, 25.0f);
        linearDamper.damping = damping;
        expDamper.halflife = damping;

        DrawSlider({SELECTION_MENU_WIDTH, 90 + 16, 100, 16}, "Target FPS", TextFormat("%.0f", targetFps), &targetFps, 10.0f, 60.0f);
        SetTargetFPS(targetFps);
    }
};