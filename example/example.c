// Required for sleep and in-flash textures.
#include "pico/stdlib.h" 

// Memory reporting.
#include "sfe_pico.h"

#include "raylib.h"
#include <stdio.h>

#include "example_assets.h"
#include "colours.h"
#include "bunnymark.h"
#include "shapes.h"
#include "fps_maze.h"
#include "top_down_maze.h"
#include "waving_cubes.h"

typedef enum 
{
    COLOURS,
    SIMPLE_SHAPES,
    BUNNIES,
    WAVING_CUBES,
    CUBICMAP,
    FIRST_PERSON_MAZE
} DemoModes;

DemoModes currentMode = SIMPLE_SHAPES;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------

    // Also used to test that the screen gets clamped by force.
    // Note: to allocate this to SRAM, make sure InitWindow is first before all other allocations and that your stack is rather small!
    // For larger screens, it'll go to PSRAM instead.
    InitWindow(320, 240, "pico raylib example");

    printf("[EXAMPLE] Total allocated after RLSW init: %d bytes\n", sfe_mem_used());

    // Combat microstutters of cases where DMA was ahead of raylib by capping to maximum theoretical
    SetTargetFPS(40);              
    //--------------------------------------------------------------------------------------

    waving_cubes_init();

    bunnymark_init();
    printf("[EXAMPLE] Total allocated after bunny load: %d bytes\n", sfe_mem_used());

    first_person_maze_init();
    cubicmap_init();
    assets_init();
    printf("[EXAMPLE] Total allocated after maze mesh generate: %d bytes\n", sfe_mem_used());

    bool switchLock = false;

    printf("[EXAMPLE] Total allocated after all assets init: %d bytes\n", sfe_mem_used());

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        time += GetFrameTime();

        if (IsKeyPressed(KEY_X) && !switchLock)
        {
            printf("[EXAMPLE] Switching modes.\n");
            currentMode++;
            if (currentMode > FIRST_PERSON_MAZE)
            {
                // NOTE: Drop in COLOURS to debug your LCD and see if the colours are displayed correctly over the
                // SPI driver, as some chips swap bits and bytes expected.  Otherwise for a normal demo, prefer
                // COLOURS instead.
                currentMode = SIMPLE_SHAPES; 
                SetWindowSize(160, 135);  // Reset to a smaller size to test buffer reallocation.
            }

            switchLock = true;
        }
        else if (!IsKeyPressed(KEY_X))
        {
            switchLock = false;
        }

        // Update
        switch (currentMode)
        {
            case COLOURS:
                colours_update();
                break;
            case SIMPLE_SHAPES:
                simple_shapes_update();
                break;
            case BUNNIES:
                bunnymark_update();
                break;
            case WAVING_CUBES:
                waving_cubes_update();
                break;
            case CUBICMAP:
                cubicmap_update();
                break;
            case FIRST_PERSON_MAZE:
                first_person_maze_update();
                break;
            default:
                break;
        }

        // Draw

        BeginDrawing();
            switch (currentMode)
            {
                case COLOURS:
                    colours_draw();
                    break;
                case SIMPLE_SHAPES:
                    simple_shapes_draw();
                    break;
                case BUNNIES:
                    bunnymark_draw();
                    break;
                case WAVING_CUBES:
                    waving_cubes_draw();
                    break;
                case CUBICMAP:
                    cubicmap_draw();
                    break;
                case FIRST_PERSON_MAZE:
                    first_person_maze_draw();
                    break;
                default:
                    break;
            }            
        EndDrawing();

        printf("[EXAMPLE] Frame time: %f seconds\n", GetFrameTime());
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}