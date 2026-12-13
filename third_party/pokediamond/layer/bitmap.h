#ifndef LAYER_BITMAP_H
#define LAYER_BITMAP_H

#include <nitro/types.h>

typedef struct Bitmap {
    const u8 *pixels;
    u16 width;
    u16 height;
} Bitmap;

#endif // LAYER_BITMAP_H
