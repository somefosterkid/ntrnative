#ifndef LAYER_BACKGROUND_H
#define LAYER_BACKGROUND_H

#include <nitro/types.h>

typedef struct Background {
    void *tilemapBuffer;
    u32 bufferSize;
    u32 baseTile;
    union { int xOffset; fx32 hOffset; };
    union { int yOffset; fx32 vOffset; };
    union { u8 type; u8 mode; };
    union { u8 screenSize; u8 size; };
    u8 colorMode;
    u8 tileSize;
    u16 rotation;
    u16 unk22;
    fx32 xScale;
    fx32 yScale;
    union { int xCenter; fx32 centerX; };
    union { int yCenter; fx32 centerY; };
} Background;

#endif // LAYER_BACKGROUND_H
