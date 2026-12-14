#include "raylib.h"
#include "example_assets.h"
#include "colours.h"

typedef enum CurrentColor
{
    CURRENTRED = 0,
    CURRENTYELLOW,
    CURRENTGREEN,
    CURRENTBLUE,
    CURRENTPURPLE,
    CURRENTCYAN
} CurrentColor;

static CurrentColor currentColor = CURRENTRED;
static bool coloursButtonLock = false;

void colours_update(void)
{
    if (IsKeyPressed(KEY_A) && !coloursButtonLock)
    {
        currentColor++;
        if (currentColor > CURRENTCYAN) 
        {
            currentColor = CURRENTRED;
        }
        coloursButtonLock = true;
    }
    else if (!IsKeyPressed(KEY_A))
    {
        coloursButtonLock = false;
    }
}

void colours_draw(void)
{
    switch (currentColor)
    {
        case CURRENTRED:
            ClearBackground((Color){ 255, 0, 0, 255});
            DrawText("RED", 20, 50, 10, RAYWHITE);
            break;
        case CURRENTYELLOW:
            ClearBackground((Color){ 255, 255, 0, 255});
            DrawText("YELLOW", 20, 50, 10, RAYWHITE);
            break;
        case CURRENTGREEN:
            ClearBackground((Color){ 0, 255, 0, 255});
            DrawText("GREEN", 20, 50, 10, RAYWHITE);
            break;
        case CURRENTBLUE:
            ClearBackground((Color){ 0, 0, 255, 255});
            DrawText("BLUE", 20, 50, 10, RAYWHITE);
            break;
        case CURRENTPURPLE:
            ClearBackground((Color){ 255, 0, 255, 255});
            DrawText("PURPLE", 20, 50, 10, RAYWHITE);
            break;
        case CURRENTCYAN:
            ClearBackground((Color){ 0, 255, 255, 255});
            DrawText("CYAN", 20, 50, 10, RAYWHITE);
            break;
    }

    DrawText("Press A to change colour", 20, 20, 10, DARKGRAY);
}