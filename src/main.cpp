#include <string>

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#include "Spring.hpp"

#define WINDOW_WIDTH    320
#define WINDOW_HEIGHT   320

#define COLOR_CLEAR     {0, 0, 0, 0}
#define COLOR_GRAY      {16, 16, 16, 255}
#define COLOR_RED       {255, 0, 0, 255}
#define COLOR_GREEN     {0, 255, 0, 255}
#define COLOR_BLUE      {0, 0, 255, 255}

int main(int, char**)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Spring Damper");

    float targetFps = 60;

    Rectangle guiAreaBounds = {0, 0, WINDOW_WIDTH, 64};

    float damping = 10.0f;
    float frequency = 0.6f;
    Spring springX = Spring(damping, frequency);

    Vector2 targetPos = {WINDOW_WIDTH / 1.5f, WINDOW_HEIGHT / 1.5f};
    Vector2 damperPos = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};
    Vector2 unstableDamperPos = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};

    while (!WindowShouldClose())
    {
        Vector2 mousePos = GetMousePosition();
        bool isMouseOverGui = CheckCollisionPointRec(mousePos, guiAreaBounds);
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !isMouseOverGui)
        {
            targetPos = mousePos;
        }

        ClearBackground(COLOR_CLEAR);

        BeginDrawing();

            // Target
            DrawCircleLinesV(targetPos, 4, COLOR_RED);

            // Unstable Damper
            // Overshots at low fps and high damping values (when damping * dt > 1)
            damperPos.x = springX.StepUnstable(damperPos.x, targetPos.x, GetFrameTime());
            DrawCircleLinesV(damperPos, 6, COLOR_BLUE);

            // Stable Damper
            damperPos.x = springX.Step(damperPos.x, targetPos.x, GetFrameTime());
            DrawCircleLinesV(damperPos, 8, COLOR_GREEN);

            // GUI Area Rect
            DrawRectangleLines(guiAreaBounds.x, guiAreaBounds.y, guiAreaBounds.width, guiAreaBounds.height, COLOR_GRAY);

            // Damping Slider
            GuiSlider({70, 5, 100, 16}, "Damping", TextFormat("%.2f", damping), &damping, 0.0f, 50.0f);
            springX.damping = damping;

            // Frequency Slider
            GuiSlider({70, 5 + 16, 100, 16}, "Frequency", TextFormat("%.2f", frequency), &frequency, 0.0f, 50.0f);
            springX.frequency = frequency;

            // Target FPS Slider
            GuiSlider({70, 5 + 16 * 2, 100, 16}, "Target FPS", TextFormat("%i", (int)roundf(targetFps)), &targetFps, 1.0f, 150.0f);
            SetTargetFPS((int)roundf(targetFps));
            
        EndDrawing();
    }

    CloseWindow();
}
