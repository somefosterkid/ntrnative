#ifndef POKEHEARTGOLD_SOFTWARE_SPRITE_H
#define POKEHEARTGOLD_SOFTWARE_SPRITE_H

#include "global.h"

struct SoftwareSpriteChars;
struct SoftwareSpritePalette;
struct SoftwareSpriteManager;

typedef struct SoftwareSprite {
    NNSG2dSVec2 position;
    NNSG2dSVec2 center;
    NNSG2dSVec2 dimensions;
    fx32 scaleX;
    fx32 scaleY;
    int priority;
    int rotation;
    BOOL inUse;
    BOOL visible;
    NNSG2dImageAttr *attributes;
    u32 vramAddressChars;
    u32 vramAddressPalette;
    u32 paletteSlot;
    BOOL flipH;
    BOOL flipV;
    GXRgb diffuse;
    u8 alpha;
} SoftwareSprite;

typedef struct SoftwareSpriteTemplate {
    struct SoftwareSpriteManager *softSpriteMan;
    struct SoftwareSpriteChars *chars;
    struct SoftwareSpritePalette *palette;
    s16 xPos;
    s16 yPos;
    u16 rotation;
    fx32 alpha;
    int priority;
    u16 paletteSlot;
} SoftwareSpriteTemplate;

#endif
