#include <string>
#include <vector>
#include <memory>

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#include "Config.h"

#include "scenes/Scene.h"
#include "scenes/UnstableVsExact.h"

std::vector<Scene*> scenes =
{
    new Scenes::UnstableVsExact("Unstable vs Exact damper"),
};

int main(int, char**)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Spring Damper");

    while (!WindowShouldClose())
    {
        BeginDrawing();

            ClearBackground(COLOR_CLEAR);
            scenes[0]->Render();

        EndDrawing();
    }

    CloseWindow();

    for (const auto& scene : scenes)
        delete scene;
}
