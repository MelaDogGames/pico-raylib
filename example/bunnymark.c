#include "bunnymark.h"
#include "example_assets.h"
#include "raylib.h"
#include <stddef.h>
#include <malloc.h>

#define MAX_BUNNIES 800 // Don't have much stack space on embedded.

typedef struct Bunny {
    Vector2 position;
    Vector2 speed;
    Color color;
} Bunny;

static Bunny* bunnies = NULL;
static int bunniesCount = 0;           // Bunnies counter

// Check for corruption across entire bunny array.  Useful for detecting issues with Flash storage.
// void check_all_bunnies(const char* phase)
// {
//     if (bunniesCount == 0) return;  // Don't check if no bunnies exist
    
//     for (int i = 0; i < bunniesCount; i++) {
//         int is_corrupted = (bunnies[i].position.x != bunnies[i].position.x) ||
//                           (bunnies[i].position.y != bunnies[i].position.y) ||
//                           (bunnies[i].speed.x != bunnies[i].speed.x) ||
//                           (bunnies[i].speed.y != bunnies[i].speed.y) ||
//                           (fabsf(bunnies[i].position.x) > 60000.0f) ||
//                           (fabsf(bunnies[i].position.y) > 60000.0f) ||
//                           (fabsf(bunnies[i].speed.x) > 30000.0f) ||
//                           (fabsf(bunnies[i].speed.y) > 30000.0f);
//         if (is_corrupted) {
//             printf("[CRITICAL] Corruption at %s (bunniesCount=%d)! Bunny %d at %p: pos=(%.2f, %.2f), speed=(%.2f, %.2f)\n",
//                    phase, bunniesCount, i, (void*)&bunnies[i], bunnies[i].position.x, bunnies[i].position.y, 
//                    bunnies[i].speed.x, bunnies[i].speed.y);
//         }
//     }
// }

void bunnymark_init(void)
{
    

    bunnies = RL_MALLOC(sizeof(Bunny) * MAX_BUNNIES);
}

void bunnymark_draw(void)
{
    // static int debug_once = 0;
    // if (!debug_once) {
    //     printf("[DEBUG] Bunnies array: %p to %p (%zu bytes)\n",
    //            (void*)bunnies, (void*)((uintptr_t)bunnies + MAX_BUNNIES * sizeof(Bunny)), 
    //            MAX_BUNNIES * sizeof(Bunny));
    //     printf("[DEBUG] texBunny at %p (id=%u, %dx%d)\n", 
    //            (void*)&texBunny, texBunny.id, texBunny.width, texBunny.height);
    //     debug_once = 1;
    // }
    
    //check_all_bunnies("START_DRAW");
    
    ClearBackground(RAYWHITE);

    for (int i = 0; i < bunniesCount; i++)
    {
        // These calls are not batched, it's all RLSW and less than 8000 units which 8192 is the default unit size.
        DrawTexture(texBunny, (int)bunnies[i].position.x, (int)bunnies[i].position.y, bunnies[i].color);
    }

    //check_all_bunnies("END_DRAW");
    
    DrawRectangle(0, 0, screenWidth, 40, BLACK);
    DrawText(TextFormat("bunnies: %i", bunniesCount), 120, 10, 20, GREEN);

    DrawFPS(0, 0);
}

void add_bunnies(void)
{
    // Create more bunnies
    for (int i = 0; i < 10; i++)
    {
        if (bunniesCount < MAX_BUNNIES)
        {
            bunnies[bunniesCount].position.x = GetRandomValue(50, 200);
            bunnies[bunniesCount].position.y = GetRandomValue(50, 200);
            bunnies[bunniesCount].speed.x = (float)GetRandomValue(-250, 250);
            bunnies[bunniesCount].speed.y = (float)GetRandomValue(-250, 250);
            bunnies[bunniesCount].color = (Color){ GetRandomValue(50, 240),
                                                GetRandomValue(80, 240),
                                                GetRandomValue(100, 240), 255 };
            bunniesCount++;
        }
    }
}

void bunnymark_update(void)
{
    //check_all_bunnies("START_UPDATE");
    
    if (IsKeyPressed(KEY_A))
    {
        add_bunnies();
    }

#ifdef AUTOEXAMPLE
    // For 1 second, pretend button is held.
    if ((time > 2.0) && (time < 3.0))
    {
        add_bunnies();
    }
#endif // AUTOEXAMPLE

    // Update bunnies
    for (int i = 0; i < bunniesCount; i++)
    {
        float dt = GetFrameTime();
        bunnies[i].position.x += bunnies[i].speed.x * dt;
        bunnies[i].position.y += bunnies[i].speed.y * dt;

        if (((bunnies[i].position.x + (float)texBunny.width/2) > GetScreenWidth()) ||
            ((bunnies[i].position.x + (float)texBunny.width/2) < 0)) 
        {
            bunnies[i].speed.x *= -1;
            // Force to re-enter boundary
            bunnies[i].position.x += bunnies[i].speed.x*GetFrameTime();
        }
        if (((bunnies[i].position.y + (float)texBunny.height/2) > GetScreenHeight()) ||
            ((bunnies[i].position.y + (float)texBunny.height/2 - 40) < 0)) 
        {
            bunnies[i].speed.y *= -1;
            // Force to re-enter boundary
            bunnies[i].position.y += bunnies[i].speed.y*GetFrameTime();
        }
    }
    
    //check_all_bunnies("END_UPDATE");

    // No hardware buttons.  Cycle through examples automatically.
#ifdef AUTOEXAMPLE
    if (time > 10.0)
    {
        time = 0.0;
        currentMode++;
    }
#endif // AUTOEXAMPLE
}