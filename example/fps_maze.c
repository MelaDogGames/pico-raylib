#include "fps_maze.h"
#include "example_assets.h"
#include "raylib.h"
#include "rcamera.h"

static Camera3D camera = { 0 };
static int playerCellX = 0;
static int playerCellY = 0;

void first_person_maze_init(void)
{
    camera.position = (Vector3){ 0.0f, 0.5f, 0.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 1.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void first_person_maze_draw(void)
{
    ClearBackground(RAYWHITE);

    BeginMode3D(camera);
        DrawModel(model, mapPosition, 1.0f, WHITE);                     // Draw maze map, unscaled
    EndMode3D();

    DrawTextureEx(cubicmap, (Vector2){ GetScreenWidth() - cubicmap.width*4.0f - 20, 20.0f }, 0.0f, 4.0f, WHITE);
    DrawRectangleLines(GetScreenWidth() - cubicmap.width*4 - 20, 20, cubicmap.width*4, cubicmap.height*4, GREEN);

    // Draw player position radar
    DrawRectangle(GetScreenWidth() - cubicmap.width*4 - 20 + playerCellX*4, 20 + playerCellY*4, 4, 4, RED);

    DrawFPS(10, 10);
}

void first_person_maze_update(void)
{
    Vector3 oldCamPos = camera.position;    // Store old camera position

    // Manually update camera rotation and forward so we get better control over angle per second.
    float camPitchStep = 0.0f;  
    float camYawStep = 0.0f;    
    if (IsKeyDown(KEY_LEFT)) 
    {
        camYawStep = GetFrameTime() * -0.5f * PI; // Rotate left 0.5 radians per second.
    }
    if (IsKeyDown(KEY_RIGHT))
    {
        camYawStep = GetFrameTime() * 0.5f * PI;  // Rotate right 0.5 radians per second.
    }
    if (IsKeyDown(KEY_UP))
    {
        camPitchStep = GetFrameTime() * -0.5f * PI;   // Rotate up 0.5 radians per second.
    }
    if (IsKeyDown(KEY_DOWN))
    {
        camPitchStep = GetFrameTime() * 0.5f * PI;    // Rotate down 0.5 radians per second.
    }
    CameraPitch(&camera, camPitchStep, true, false, false);
    CameraYaw(&camera, camYawStep, false);

    if (IsKeyDown(KEY_W)) 
    {
        CameraMoveForward(&camera, GetFrameTime() * 3.0f, true);  // Move forward 2 units per second.
    }

    // Check player collision (we simplify to 2D collision detection)
    Vector2 playerPos = { camera.position.x, camera.position.z };
    float playerRadius = 0.1f;  // Collision radius (player is modelled as a cilinder for collision)

    playerCellX = (int)(playerPos.x - mapPosition.x + 0.5f);
    playerCellY = (int)(playerPos.y - mapPosition.z + 0.5f);

    // Out-of-limits security check
    if (playerCellX < 0) playerCellX = 0;
    else if (playerCellX >= cubicmap.width) playerCellX = cubicmap.width - 1;

    if (playerCellY < 0) playerCellY = 0;
    else if (playerCellY >= cubicmap.height) playerCellY = cubicmap.height - 1;

    // Check map collisions using image data and player position against surrounding cells only
    for (int y = playerCellY - 1; y <= playerCellY + 1; y++)
    {
        // Avoid map accessing out of bounds
        if ((y >= 0) && (y < cubicmap.height))
        {
            for (int x = playerCellX - 1; x <= playerCellX + 1; x++)
            {
                // NOTE: Collision: Only checking R channel for white pixel
                if (((x >= 0) && (x < cubicmap.width)) &&
                    (bitmapCubicmap[y*cubicmap.width + x] == 255) &&
                    (CheckCollisionCircleRec(playerPos, playerRadius,
                    (Rectangle){ mapPosition.x - 0.5f + x*1.0f, mapPosition.z - 0.5f + y*1.0f, 1.0f, 1.0f })))
                {
                    // Collision detected, reset camera position
                    camera.position = oldCamPos;
                }
            }
        }
    }

    // No hardware buttons.  Cycle through examples automatically.
#ifdef AUTOEXAMPLE
    if (time > 10.0)
    {
        time = 0.0;
        currentMode++;
    }
#endif // AUTOEXAMPLE
}