#ifndef LAYER_WINDOW_TEMPLATE_H
#define LAYER_WINDOW_TEMPLATE_H

#include <nitro/types.h>

typedef struct WindowTemplate {
    union { u8 bgLayer; u8 bgId; };
    union { u8 tilemapLeft; u8 left; };
    union { u8 tilemapTop; u8 top; };
    u8 width;
    u8 height;
    u8 palette;
    u16 baseTile;
} WindowTemplate;

#endif // LAYER_WINDOW_TEMPLATE_H
