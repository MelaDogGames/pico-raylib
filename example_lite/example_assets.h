#ifndef EXAMPLE_ASSETS_H
#define EXAMPLE_ASSETS_H

#include <stdint.h>
#include "raylib.h"

#define screenWidth 320
#define screenHeight 240

extern double time;
extern Vector3 mapPosition;
extern Model model;
extern Texture2D texBunny;
extern Texture2D cubicmap;

extern const uint16_t bitmapRaybunny[];
extern const uint8_t bitmapCubicmap[];

void assets_init(void);
void assets_unload(void);

#endif // EXAMPLE_ASSETS_H