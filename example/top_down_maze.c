#include "top_down_maze.h"
#include "example_assets.h"
#include "raylib.h"

static Camera3D camera = { 0 };

void cubicmap_update(void)
{
    UpdateCamera(&camera, CAMERA_ORBITAL);

    // No hardware buttons.  Cycle through examples automatically.
#ifdef AUTOEXAMPLE
    if (time > 10.0)
    {
        time = 0.0;
        currentMode++;
    }
#endif // AUTOEXAMPLE
}

#define MAZE_SCALE 2.0f

void cubicmap_draw(void)
{
    ClearBackground(RAYWHITE);

    BeginMode3D(camera);
        DrawModel(model, mapPosition, MAZE_SCALE, WHITE);  // draw with scale so it can be seen.
    EndMode3D();

    DrawTextureEx(cubicmap, (Vector2){ screenWidth - cubicmap.width*4.0f - 20, 20.0f }, 0.0f, 4.0f, WHITE);
    DrawRectangleLines(screenWidth - cubicmap.width*4 - 20, 20, cubicmap.width*4, cubicmap.height*4, GREEN);

    DrawText("cubicmap image used to", 100, 190, 10, GRAY);
    DrawText("generate map 3d model", 100, 204, 10, GRAY);

    DrawFPS(10, 10);
}

void cubicmap_init(void)
{
    camera.position = (Vector3){ 30.0f, 20.0f, 30.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 70.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type
}