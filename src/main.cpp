#include <string>
#include <vector>
#include <memory>
#include <cmath>

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#define WINDOW_WIDTH  640
#define WINDOW_HEIGHT 480

#define SELECTION_MENU_WIDTH 200

#define COLOR_CLEAR     {0, 0, 0, 0}
#define COLOR_GRAY      {16, 16, 16, 255}
#define COLOR_RED       {255, 0, 0, 255}
#define COLOR_GREEN     {0, 255, 0, 255}
#define COLOR_BLUE      {0, 0, 255, 255}
#define COLOR_WHITE     {255, 255, 255, 255}

void DrawSlider(Rectangle rect, const char* label, const char* valueText, float* value, float minValue, float maxValue)
{
    Rectangle textRect = {rect.x + 10, rect.y, rect.width, rect.height};
    GuiSlider(rect, "", valueText, value, minValue, maxValue);
    GuiDrawText(label, textRect, 0, COLOR_GRAY);
}

void DrawTextBlock(int x, int y, const char* text)
{
    int previousVerticalAlignment = GuiGetStyle(DEFAULT, TEXT_ALIGNMENT_VERTICAL);
    GuiSetStyle(DEFAULT, TEXT_ALIGNMENT_VERTICAL, TEXT_ALIGN_TOP);
    GuiDrawText(text, {(float)x, (float)y, WINDOW_WIDTH, WINDOW_HEIGHT}, TEXT_ALIGN_LEFT, COLOR_WHITE);
    GuiSetStyle(DEFAULT, TEXT_ALIGNMENT_VERTICAL, previousVerticalAlignment);
}

int DrawDemoButton(int x, int y, const char* label)
{
    Rectangle rect = {(float)x, (float)y, SELECTION_MENU_WIDTH - 10, 16};
    int b = GuiButton(rect, "");
    rect.x += 10;
    GuiDrawText(label, rect, 0, COLOR_GRAY);
    return b;
}

#include "demos/dampingDemo.h"
#include "demos/springDemo.h"
#include "demos/suspensionDemo.h"
#include "demos/animationDemo.h"

std::unique_ptr<Demo> currentDemo = std::make_unique<DampingDemo>();

int main(int, char**)
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Spring Damper Demos");

    while (!WindowShouldClose())
    {
        BeginDrawing();

            ClearBackground(COLOR_CLEAR);

            currentDemo->Update();

            DrawTextBlock(5, 5, "Select Demo:\n");            
            if (DrawDemoButton(5, 5 + 16,     "1. Linear vs Exponential Damping")) currentDemo = std::make_unique<DampingDemo>();
            if (DrawDemoButton(5, 5 + 16 * 2, "2. Spring Damper"))                 currentDemo = std::make_unique<SpringDemo>();
            if (DrawDemoButton(5, 5 + 16 * 3, "3. Wheel Suspension Simulation"))   currentDemo = std::make_unique<SuspensionDemo>();
            if (DrawDemoButton(5, 5 + 16 * 4, "4. Application in Animation"))      currentDemo = std::make_unique<AnimationDemo>();

        EndDrawing();
    }

    CloseWindow();
}
