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
static void FreeResources(PoffinSpriteManager *spriteMan);
void LoadResources(PoffinSpriteManager *spriteMan);
static s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 flavor);

PoffinSpriteManager *PoffinSpriteManager_New(enum HeapID heapID, u16 maxSprites, u16 numPalettes, u16 vramType, int transferType);

void PoffinSpriteManager_Free(PoffinSpriteManager *spriteMan);

void InitSprites(PoffinSpriteManager *spriteMan)
{
    u8 resourceCounts[] = { 1, 1, 1, 1 };

    spriteMan->spriteList = SpriteList_InitRendering(spriteMan->maxSprites, &spriteMan->renderer, spriteMan->heapID);

    resourceCounts[SPRITE_RESOURCE_PLTT] = spriteMan->numPalettes;

    for (u32 i = 0; i < 4; i++) {
        spriteMan->ownedResources[i] = SpriteResourceCollection_New(resourceCounts[i], i, spriteMan->heapID);
        spriteMan->unownedResources[i] = SpriteResourceList_New(resourceCounts[i], spriteMan->heapID);

        for (u32 j = 0; j < spriteMan->unownedResources[i]->capacity; j++) {
            spriteMan->unownedResources[i]->resources[j] = NULL;
        }
    }

    LoadResources(spriteMan);

    spriteMan->poffinList = Heap_Alloc(spriteMan->heapID, sizeof(PoffinSpriteItem));
    MI_CpuClear8(spriteMan->poffinList, sizeof(PoffinSpriteItem));
}

void FreeResources(PoffinSpriteManager *spriteMan);

void PoffinSpriteManager_DrawSprites(PoffinSpriteManager *spriteMan);

PoffinSprite *PoffinSprite_New(PoffinSpriteManager *spriteMan, enum PoffinType type, u16 x, u16 y, u16 z, u8 bgPriority, u8 priority, BOOL onSubScreen);

void PoffinSprite_UpdateType(PoffinSpriteManager *spriteMan, PoffinSprite *sprite, enum PoffinType poffinType);

void PoffinSprite_Free(PoffinSpriteManager *spriteMan, PoffinSprite *poffinSprite);

void LoadResources(PoffinSpriteManager *spriteMan);

s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 type);
