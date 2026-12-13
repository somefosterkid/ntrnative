#ifndef LAYER_WINDOW_H
#define LAYER_WINDOW_H

#include <nitro/types.h>

typedef struct Window {
    BgConfig *bgConfig;
    union { u8 bgLayer; u8 bgId; };
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 width;
    u8 height;
    union { u8 palette; u8 paletteNum; };
    u16 baseTile:15; u16 colorMode:1;
    union { void *pixels; void *pixelBuffer; };
} Window;

#endif // LAYER_WINDOW_H
