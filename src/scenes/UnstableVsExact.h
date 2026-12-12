#pragma once

#include <raylib.h>

#include "../Config.h"
#include "Scene.h"

namespace Scenes
{
    class UnstableVsExact : public Scene
    {
    public:
        UnstableVsExact(const char* name) : Scene(name) {}
        void Render() override;

    private:
        Vector2 targetPos =         {WINDOW_WIDTH - 100, WINDOW_HEIGHT / 1.5f};
        Vector2 unstableDamperPos = {WINDOW_WIDTH - 100, WINDOW_HEIGHT / 2.0f};
        Vector2 exactDamperPos =    {WINDOW_WIDTH - 100, WINDOW_HEIGHT / 2.0f};
        float targetFps = 30.0f;
        float damping = 50.0f;
    };
}