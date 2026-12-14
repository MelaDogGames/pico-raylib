// Memory reporting.
#include "sfe_pico.h"

#include "raylib.h"
#include <stdio.h>

#include "example_assets.h"
#include "colours.h"
#include "bunnymark.h"
#include "shapes.h"

// THE IMAGE API DOES NOT SUPPORT 3D
typedef enum 
{
    COLOURS,
    SIMPLE_SHAPES,
    BUNNIES,
    WAVING_CUBES
} DemoModes;

DemoModes currentMode = SIMPLE_SHAPES;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------

    // We initialize the driver manually if we want to just use the Image API on its own.
    
    printf("[EXAMPLE] Total allocated after RLSW init: %d bytes\n", sfe_mem_used());

    bunnymark_init();
    printf("[EXAMPLE] Total allocated after bunny load: %d bytes\n", sfe_mem_used());

    assets_init();
    printf("[EXAMPLE] Total allocated after assets generate: %d bytes\n", sfe_mem_used());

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

    return 0;
}
