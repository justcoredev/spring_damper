#include "UnstableVsExact.h"

#include <cmath>
#include <raylib.h>
#include <raygui.h>

#include "../Config.h"
#include "../Damper.h"

namespace Scenes
{
    void UnstableVsExact::Render()
    {
        Rectangle guiAreaBounds = {0, 0, WINDOW_WIDTH, 64};
        Vector2 mousePos = GetMousePosition();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(mousePos, guiAreaBounds))
        {
            targetPos = mousePos;
        }

        unstableTrail.Update(unstableDamperPos);
        exactTrail.Update(exactDamperPos);

        unstableDamperPos.x = Damper::LinearUnstable(unstableDamperPos.x, targetPos.x, damping, GetFrameTime());
        DrawCircleLinesV(unstableDamperPos, 6, COLOR_BLUE);

        exactDamperPos.x = Damper::LinearExact(exactDamperPos.x, targetPos.x, damping, GetFrameTime());
        DrawCircleLinesV(exactDamperPos, 8, COLOR_GREEN);

        DrawCircleLinesV(targetPos, 4, COLOR_RED);

        GuiSlider({70, 5, 100, 16}, "Damping", TextFormat("%.2f", damping), &damping, 0.0f, 50.0f);
        GuiSlider({70, 5 + 16, 100, 16}, "Target FPS", TextFormat("%i", (int)roundf(targetFps)), &targetFps, 1.0f, 150.0f);
        SetTargetFPS((int)roundf(targetFps));

        DrawRectangleLines(guiAreaBounds.x, guiAreaBounds.y, guiAreaBounds.width, guiAreaBounds.height, COLOR_GRAY);
    }
}
