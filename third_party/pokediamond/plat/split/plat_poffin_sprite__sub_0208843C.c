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

PoffinSpriteManager *PoffinSpriteManager_New(enum HeapID heapID, u16 maxSprites, u16 numPalettes, u16 vramType, int transferType);

void PoffinSpriteManager_Free(PoffinSpriteManager *spriteMan);

void InitSprites(PoffinSpriteManager *spriteMan);

void FreeResources(PoffinSpriteManager *spriteMan)
{
    Heap_Free(spriteMan->poffinList);
    SpriteList_Delete(spriteMan->spriteList);
    SpriteTransfer_ResetCharTransferList(spriteMan->unownedResources[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransferList(spriteMan->unownedResources[SPRITE_RESOURCE_PLTT]);

    for (u32 i = 0; i < 4; i++) {
        SpriteResourceList_Delete(spriteMan->unownedResources[i]);
        SpriteResourceCollection_Delete(spriteMan->ownedResources[i]);
    }
}

void PoffinSpriteManager_DrawSprites(PoffinSpriteManager *spriteMan)
{
    SpriteList_Update(spriteMan->spriteList);
}

PoffinSprite *PoffinSprite_New(PoffinSpriteManager *spriteMan, enum PoffinType type, u16 x, u16 y, u16 z, u8 bgPriority, u8 priority, BOOL onSubScreen)
{
    s16 index = GetAvailableIndex(spriteMan, type);

    if (index < 0) {
        GF_ASSERT(FALSE);
        return NULL;
    }

    PoffinSprite *poffinSprite = Heap_Alloc(spriteMan->heapID, sizeof(PoffinSprite));
    MI_CpuClear8(poffinSprite, sizeof(PoffinSprite));
    poffinSprite->index = index;

    u8 vRamType;
    if (onSubScreen == FALSE) {
        vRamType = NNS_G2D_VRAM_TYPE_2DMAIN;
    } else {
        vRamType = NNS_G2D_VRAM_TYPE_2DSUB;
    }

    SpriteResource *resource = spriteMan->unownedResources[SPRITE_RESOURCE_PLTT]->resources[index];

    SpriteResourceCollection_ModifyPalette(
        spriteMan->ownedResources[SPRITE_RESOURCE_PLTT],
        spriteMan->unownedResources[SPRITE_RESOURCE_PLTT]->resources[index],
        NARC_INDEX_GRAPHIC__PORUACT,
        3 + type,
        FALSE,
        spriteMan->heapID);
    SpriteTransfer_ReplacePlttData(spriteMan->unownedResources[SPRITE_RESOURCE_PLTT]->resources[index]);

    ManagedSprite *managedSprite = Heap_Alloc(spriteMan->heapID, sizeof(ManagedSprite));

    managedSprite->resourceHeaderList = Heap_Alloc(spriteMan->heapID, sizeof(SpriteResourcesHeaderList));
    managedSprite->resourceHeaderList->headers = Heap_Alloc(spriteMan->heapID, sizeof(SpriteResourcesHeader));
    managedSprite->resourceHeader = managedSprite->resourceHeaderList->headers;

    SpriteResourcesHeader_Init(
        managedSprite->resourceHeader,
        0xe000,
        0xe000 + index,
        0xe000,
        0xe000,
        -1,
        -1,
        FALSE,
        bgPriority,
        spriteMan->ownedResources[SPRITE_RESOURCE_CHAR],
        spriteMan->ownedResources[SPRITE_RESOURCE_PLTT],
        spriteMan->ownedResources[SPRITE_RESOURCE_CELL],
        spriteMan->ownedResources[SPRITE_RESOURCE_ANIM],
        NULL,
        NULL);

    AffineSpriteListTemplate spriteTemplate;
    spriteTemplate.list = spriteMan->spriteList;
    spriteTemplate.resourceData = managedSprite->resourceHeader;
    spriteTemplate.position.x = FX32_CONST(x);
    spriteTemplate.position.y = FX32_CONST(y);
    spriteTemplate.position.z = FX32_CONST(z);

    if (vRamType == NNS_G2D_VRAM_TYPE_2DSUB) {
        spriteTemplate.position.y += FX32_CONST(192);
    }

    spriteTemplate.affineScale.x = FX32_ONE;
    spriteTemplate.affineScale.y = FX32_ONE;
    spriteTemplate.affineScale.z = FX32_ONE;
    spriteTemplate.affineZRotation = 0;
    spriteTemplate.priority = priority;
    spriteTemplate.vramType = vRamType;
    spriteTemplate.heapID = spriteMan->heapID;

    managedSprite->sprite = SpriteList_AddAffine(&spriteTemplate);

    if (managedSprite->sprite != NULL) {
        Sprite_SetAnim(managedSprite->sprite, 0);
        u32 palette = SpriteTransfer_GetPlttOffset(resource, vRamType);
        Sprite_SetExplicitPalette(managedSprite->sprite, palette);
    } else {
        GF_ASSERT(FALSE);
    }

    poffinSprite->sprite = managedSprite;
    return poffinSprite;
}

void PoffinSprite_UpdateType(PoffinSpriteManager *spriteMan, PoffinSprite *sprite, enum PoffinType poffinType)
{
    SpriteResource *resource = spriteMan->unownedResources[SPRITE_RESOURCE_PLTT]->resources[sprite->index];

    SpriteResourceCollection_ModifyPalette(spriteMan->ownedResources[SPRITE_RESOURCE_PLTT], resource, NARC_INDEX_GRAPHIC__PORUACT, 3 + poffinType, FALSE, spriteMan->heapID);
    SpriteTransfer_ReplacePlttData(resource);
}

void PoffinSprite_Free(PoffinSpriteManager *spriteMan, PoffinSprite *poffinSprite)
{
    Sprite_DeleteAndFreeResources(poffinSprite->sprite);

    spriteMan->poffinList[poffinSprite->index].inUse = FALSE;
    spriteMan->poffinList[poffinSprite->index].index = 0;
    spriteMan->poffinList[poffinSprite->index].type = 0;

    Heap_Free(poffinSprite);
}

void LoadResources(PoffinSpriteManager *spriteMan);

s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 type);
