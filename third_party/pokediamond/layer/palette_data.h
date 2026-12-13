#ifndef LAYER_PALETTE_DATA_H
#define LAYER_PALETTE_DATA_H

#include <nitro/types.h>
#include "palette_buffer.h"

typedef struct PaletteData {
    union { PaletteBuffer buffers[14]; PaletteBuffer pltt[14]; };
    union {
        struct { u16 unk118_0:2; u16 activeFadePalettes:14; u16 unk11a_0:14; u16 unk11a_e:1; u16 unk11a_f:1; };   // D/P
        struct { u16 selectedFlag:2; u16 selectedBuffers:14; u16 fadedBuffers:14; u16 fadeInProgress:1; u16 autoTransparent:1; };   // Platinum
    };
    union { u8 forceExit; u8 unk11c; };
    u8 unk11d;
    u16 unk11e;
} PaletteData;

#endif // LAYER_PALETTE_DATA_H
