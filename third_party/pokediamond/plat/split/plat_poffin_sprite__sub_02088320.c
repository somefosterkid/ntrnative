#include "poffin_sprite.h"

#include <nitro.h>

#include "constants/narc.h"

#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

void InitSprites(PoffinSpriteManager *spriteMan);
void FreeResources(PoffinSpriteManager *spriteMan);
void LoadResources(PoffinSpriteManager *spriteMan);
s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 flavor);

PoffinSpriteManager *PoffinSpriteManager_New(enum HeapID heapID, u16 maxSprites, u16 numPalettes, u16 vramType, int transferType)
{
    PoffinSpriteManager *spriteMan = Heap_Alloc(heapID, sizeof(PoffinSpriteManager));
    MI_CpuClear8(spriteMan, sizeof(PoffinSpriteManager));

    spriteMan->heapID = heapID;

    if (maxSprites > 16) {
        spriteMan->numPalettes = 16;
    } else {
        spriteMan->numPalettes = numPalettes;
    }

    spriteMan->maxSprites = maxSprites;
    spriteMan->vramType = vramType;
    spriteMan->transferType = transferType;

    InitSprites(spriteMan);
    return spriteMan;
}

void PoffinSpriteManager_Free(PoffinSpriteManager *spriteMan)
{
    FreeResources(spriteMan);
    MI_CpuClear8(spriteMan, sizeof(PoffinSpriteManager));
    Heap_Free(spriteMan);
}

void InitSprites(PoffinSpriteManager *spriteMan);

void FreeResources(PoffinSpriteManager *spriteMan);

void PoffinSpriteManager_DrawSprites(PoffinSpriteManager *spriteMan);

PoffinSprite *PoffinSprite_New(PoffinSpriteManager *spriteMan, enum PoffinType type, u16 x, u16 y, u16 z, u8 bgPriority, u8 priority, BOOL onSubScreen);

void PoffinSprite_UpdateType(PoffinSpriteManager *spriteMan, PoffinSprite *sprite, enum PoffinType poffinType);

void PoffinSprite_Free(PoffinSpriteManager *spriteMan, PoffinSprite *poffinSprite);

void LoadResources(PoffinSpriteManager *spriteMan);

s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 type);
