#include "shapes.h"
#include "raylib.h"
#include "example_assets.h"

float rotation = 0.0f;

void simple_shapes_draw(void)
{
    ClearBackground(RAYWHITE);

    DrawText("some basic shapes available on raylib", 20, 20, 10, DARKGRAY);
    DrawFPS(0, 0);

    // Circle shapes and lines
    DrawCircle(screenWidth/5, 60, 17, DARKBLUE);
    DrawCircleGradient((Vector2){ screenWidth/5.0f, 110.0f }, 30, GREEN, SKYBLUE);
    DrawCircleLines(screenWidth/5, 170, 40, DARKBLUE);
    DrawEllipse(screenWidth/5, 60, 12, 10, YELLOW);
    DrawEllipseLines(screenWidth/5, 60, 15, 12, YELLOW);

    // Rectangle shapes and lines
    DrawRectangle(screenWidth/4*2 - 60, 50, 60, 30, RED);
    DrawRectangleGradientH(screenWidth/4*2 - 90, 85, 90, 65, MAROON, GOLD);
    DrawRectangleLines(screenWidth/4*2 - 40, 160, 40, 30, ORANGE);  // NOTE: Uses QUADS internally, not lines

    // Triangle shapes and lines
    DrawTriangle((Vector2){ screenWidth/4.0f *3.0f, 40.0f },
                    (Vector2){ screenWidth/4.0f *3.0f - 30.0f, 75.0f },
                    (Vector2){ screenWidth/4.0f *3.0f + 30.0f, 75.0f }, VIOLET);

    DrawTriangleLines((Vector2){ screenWidth/4.0f*3.0f, 80.0f },
                        (Vector2){ screenWidth/4.0f*3.0f - 10.0f, 115.0f },
                        (Vector2){ screenWidth/4.0f*3.0f + 10.0f, 115.0f }, DARKBLUE);

    // Polygon shapes and lines
    //printf("[EXAMPLE] Rotation: %f\n", rotation);
    DrawPoly((Vector2){ screenWidth/4.0f*3, 175 }, 6, 40, rotation, BROWN);
    DrawPolyLines((Vector2){ screenWidth/4.0f*3, 175 }, 6, 45, rotation, BROWN);
    DrawPolyLinesEx((Vector2){ screenWidth/4.0f*3, 175 }, 6, 42, rotation, 6, BEIGE);

    // NOTE: We draw all LINES based shapes together to optimize internal drawing,
    // this way, all LINES are rendered in a single draw pass
    DrawLine(18, 42, screenWidth - 18, 42, BLACK);
}

void simple_shapes_update(void)
{
    // Delta timed, not using GetTime().
    if (GetFrameTime() == 0.0f) return;
    // 60 degrees per second.
    rotation += 60.0f * GetFrameTime();

    // No hardware buttons.  Cycle through examples automatically.
#ifdef AUTOEXAMPLE
    if (time > 10.0)
    {
        time = 0.0;
        currentMode++;
    }
#endif // AUTOEXAMPLE
}