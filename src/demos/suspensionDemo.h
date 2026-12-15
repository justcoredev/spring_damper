#pragma once

#include "demo.h"
#include "dampers.h"
#include "trail.h"
#include "terrain.h"

class SuspensionDemo : public Demo{
public:
    SuspensionDemo() : Demo() {}

    Vector2 bodyPos     = {WINDOW_WIDTH * 0.4f, WINDOW_HEIGHT * 0.4f};
    Vector2 bodySize    = {100, 32};
    float bodyVelocity  = 0.0f;
    float bodyMass      = 2.0f;
    float wheelMass = 2.0f;
    float restLength = 67.2f;
    float accumulator = 0.0f;

    // Spring
    float damping       = 16.4f;
    float stiffness     = 50.0f;
    float wheelRadius   = 32.0f;
    Spring spring       = {damping, stiffness};
    Vector2 springPos   = {bodyPos.x, bodyPos.y + restLength};
    
    float gravity       = 100.0f;

    Trail trail                 = {0.01f, 100.0f, COLOR_GREEN};

    Terrain terrain             = {};
    float terrainHeightScale    = 30.0f;
    float terrainBaseHeight     = WINDOW_HEIGHT * 0.75f;
    float terrainSpeed          = 2.5f;

    float time = 0.0f;

    float SampleToWS(float sample)
    {
        return sample * terrainHeightScale + terrainBaseHeight;
    }

    void DrawTerrain()
    {
        for (int x = 0; x < WINDOW_WIDTH - 1; x++)
        {
            float y1 = SampleToWS(terrain.Sample(x, time, -terrainSpeed));
            float y2 = SampleToWS(terrain.Sample(x + 1, time, -terrainSpeed));

            DrawLine(x, y1, x + 1, y2, COLOR_BLUE);
        }
    }

    void Update() override
    {
        constexpr float ft = 1.0f / 60.0f;

        accumulator += std::min(GetFrameTime(), 0.1f);

        while (accumulator >= ft)
        {
            time += ft;

            // Relative suspension displacement
            float relativeY = springPos.y - bodyPos.y;

            // Spring acceleration in relative coordinates
            float springAcceleration = spring.GetAcceleration(restLength - relativeY);

            // Equal and opposite spring reaction on the body
            float bodyAcceleration = gravity - springAcceleration * (wheelMass / (bodyMass + wheelMass));

            bodyVelocity += bodyAcceleration * ft;
            bodyPos.y += bodyVelocity * ft;

            relativeY = spring.Step(relativeY, restLength, ft);

            springPos.y = bodyPos.y + relativeY;

            // Ground collision

            float ground = SampleToWS(terrain.Sample(springPos.x, time, -terrainSpeed));
            float maxWheelY = ground - wheelRadius;

            if (springPos.y > maxWheelY)
            {
                springPos.y = maxWheelY;
                // Just remove relative velocity at contact
                spring.AddVelocity(-spring.GetVelocity());
            }

            accumulator -= ft;
        }

        // Drawing
        DrawTerrain();

        DrawRectangleLines(bodyPos.x - bodySize.x * 0.5f, bodyPos.y - bodySize.y * 0.5f, bodySize.x, bodySize.y, COLOR_GREEN);
        DrawCircleLinesV(springPos, wheelRadius, COLOR_GREEN);
        DrawCircleLines(bodyPos.x, bodyPos.y + restLength, 8, COLOR_RED);

        DrawLine(bodyPos.x, bodyPos.y, springPos.x, springPos.y, COLOR_BLUE);
        DrawLine(bodyPos.x + 4, bodyPos.y, bodyPos.x + 4, bodyPos.y + bodyVelocity, COLOR_RED);
        //DrawLine(springPos.x - 4, springPos.y, springPos.x - 4, springPos.y + spring.GetVelocity(), COLOR_RED);

        DrawTextBlock(0, WINDOW_HEIGHT - 16, TextFormat("Body Velocity = %.5f", bodyVelocity));

        DrawSlider({WINDOW_WIDTH - 200, 126, 150, 16}, "Damping", TextFormat("%.2f", damping), &damping, 0.0f, 100.0f);
        spring.damping = damping;

        DrawSlider({WINDOW_WIDTH - 200, 126 + 16, 150, 16}, "Stiffness", TextFormat("%.1f", stiffness), &stiffness, 0.0f, 100.0f);
        spring.stiffness = stiffness;

        DrawSlider({WINDOW_WIDTH - 200, 126 + 16 * 2, 150, 16}, "Sus Rest Length", TextFormat("%.1f", restLength), &restLength, 0.0f, 100.0f);
        DrawSlider({WINDOW_WIDTH - 200, 126 + 16 * 3, 150, 16}, "Terrain Speed", TextFormat("%.1f", terrainSpeed), &terrainSpeed, 0.0f, 5.0f);

        const char* note =
            "Blue  - suspension spring.\n"
            "Green - vehicle body and wheel.\n"
            "Red   - rest position and velocity vectors.\n"
            "The spring connects two masses: the body and the wheel.\n"
            "Spring forces produce equal and opposite reactions on both masses.\n"
            "The wheel is constrained by the moving terrain through ground collision.\n"
            "Adjust damping, stiffness, rest length and terrain speed to explore\n"
            "how the suspension responds to this cool uneven terrain.\n";

        DrawTextBlock(SELECTION_MENU_WIDTH, 5, note);
    }
};
