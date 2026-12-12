#include <raylib.h>

#include "Spring.hpp"

#define WINDOW_WIDTH    320
#define WINDOW_HEIGHT   240

#define COLOR_CLEAR     {0, 0, 0, 0}
#define COLOR_RED       {255, 0, 0, 255}
#define COLOR_GREEN     {0, 255, 0, 255}

int main(int, char**)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Spring Damper");
    SetTargetFPS(60);

    Spring springX = Spring(10.0f, 0.6f);

    Vector2 targetPos = {WINDOW_WIDTH / 1.5f, WINDOW_HEIGHT / 1.5f};
    Vector2 damperPos = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2};

    while (!WindowShouldClose())
    {
        ClearBackground(COLOR_CLEAR);
        BeginDrawing();

        DrawCircleLines(targetPos.x, targetPos.y, 4, COLOR_RED);

        damperPos.x = springX.Step(damperPos.x, targetPos.x, GetFrameTime());
        DrawCircleLines(damperPos.x, damperPos.y, 8, COLOR_GREEN);

        EndDrawing();
    }

    CloseWindow();
}
