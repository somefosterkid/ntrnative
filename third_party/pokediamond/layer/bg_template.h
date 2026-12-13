#ifndef LAYER_BG_TEMPLATE_H
#define LAYER_BG_TEMPLATE_H

#include <nitro/types.h>

typedef struct BgTemplate {
    u32 x;
    u32 y;
    u32 bufferSize;
    u32 baseTile;
    union { u8 screenSize; u8 size; };
    u8 colorMode;
    u8 screenBase;
    u8 charBase;
    u8 bgExtPltt;
    u8 priority;
    u8 areaOver;
    u8 dummy;
    BOOL mosaic;
} BgTemplate;

#endif // LAYER_BG_TEMPLATE_H
