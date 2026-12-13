#ifndef LAYER_PALETTE_FADE_CONTROL_H
#define LAYER_PALETTE_FADE_CONTROL_H

#include <nitro/types.h>

typedef struct PaletteFadeControl {
    union { u16 unfadedMask; u16 selectedPalettes; };
    union {
        struct { u16 delay:6; u16 y:5; u16 targetY:5; u16 blendColor:15; u16 yDec:1; u16 deltaY:4; u16 delayCounter:6; u16 unk06_a:6; };   // D/P
        struct { u16 wait:6; u16 cur:5; u16 end:5; u16 target:15; u16 sign:1; u16 step:4; u16 waitStep:6; u16 unused:6; };   // Platinum
    };
} PaletteFadeControl;

#endif // LAYER_PALETTE_FADE_CONTROL_H
