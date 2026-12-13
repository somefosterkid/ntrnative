#ifndef LAYER_GRAPHICS_MODES_H
#define LAYER_GRAPHICS_MODES_H

#include <nitro/types.h>

typedef struct GraphicsModes {
    union { GXDispMode displayMode; GXDispMode dispMode; };
    union { GXBGMode mainBgMode; GXBGMode bgMode; };
    union { GXBGMode subBgMode; GXBGMode subMode; };
    union { GXBG0As bg0As2DOr3D; GXBG0As _2d3dMode; };
} GraphicsModes;

#endif // LAYER_GRAPHICS_MODES_H
