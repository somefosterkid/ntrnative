#ifndef LAYER_PALETTE_BUFFER_H
#define LAYER_PALETTE_BUFFER_H

#include <nitro/types.h>

typedef struct PaletteBuffer {
    union { u16 *unfaded; u16 *unfadedBuf; };
    union { u16 *faded; u16 *fadedBuf; };
    union { u32 size; u32 bufSize; };
    union { struct PaletteFadeControl selected; struct PaletteFadeControl fadeCtrl; };
} PaletteBuffer;
typedef PaletteBuffer Palette;   // D/P name

#endif // LAYER_PALETTE_BUFFER_H
