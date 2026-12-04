#include "global.h"
#include "constants/heap.h"

struct SoftwareSpritePalette;

typedef struct SoftwareSpritePalette SoftwareSpritePalette;

struct SoftwareSpritePalette {
    NNSGfdPlttKey vramKey;
    NNSG2dImagePaletteProxy proxy;
};

void sub_02016050(SoftwareSpritePalette *palette);

void sub_02016050(SoftwareSpritePalette *palette) {
    palette->vramKey = 0;
    NNS_G2dInitImagePaletteProxy(&palette->proxy);
}
