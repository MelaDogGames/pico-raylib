#include "waving_cubes.h"
#include "example_assets.h"
#include "raylib.h"
#include <math.h>

static Camera3D camera = { 0 };
static float scale = 0.0f;

void waving_cubes_draw(void)
{
    // Specify the amount of blocks in each direction
    const int numBlocks = 9; // Exactly 729 cubes (4,374 triangles, around the N64 "limit" amount of 5,000).  
    // Not like the 15x15x15 = 3375 cubes in the original example, which is too much for the Pico to handle, and further from real-world.

    ClearBackground(RAYWHITE);

    BeginMode3D(camera);

        DrawGrid(10, 5.0f);

        for (int x = 0; x < numBlocks; x++)
        {
            for (int y = 0; y < numBlocks; y++)
            {
                for (int z = 0; z < numBlocks; z++)
                {
                    // Scale of the blocks depends on x/y/z positions
                    float blockScale = (x + y + z)/30.0f;

                    // Scatter makes the waving effect by adding blockScale over time
                    float scatter = sinf(blockScale*20.0f + (float)(time*4.0f));

                    // Calculate the cube position
                    Vector3 cubePos = {
                        (float)(x - (float)numBlocks/2)*(scale*5.0f) + scatter,
                        (float)(y - (float)numBlocks/2)*(scale*5.0f) + scatter,
                        (float)(z - (float)numBlocks/2)*(scale*5.0f) + scatter
                    };

                    // Pick a color with a hue depending on cube position for the rainbow color effect
                    // NOTE: This function is quite costly to be done per cube and frame,
                    // pre-catching the results into a separate array could improve performance
                    Color cubeColor = ColorFromHSV((float)(((x + y + z)*18)%360), 0.75f, 0.9f);

                    // Calculate cube size
                    // Most pico screens are tiny!
                    float cubeSize = (2.4f - scale)*blockScale * 3;

                    // And finally, draw the cube!
                    DrawCube(cubePos, cubeSize, cubeSize, cubeSize, cubeColor);
                }
            }
        }

    EndMode3D();

    DrawFPS(10, 10);
}

void waving_cubes_update(void)
{
    // Calculate time scale for cube position and size
    scale = (2.0f + (float)sin(time))*0.7f;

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

void waving_cubes_init(void)
{
    camera.position = (Vector3){ 30.0f, 20.0f, 30.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 70.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type
}