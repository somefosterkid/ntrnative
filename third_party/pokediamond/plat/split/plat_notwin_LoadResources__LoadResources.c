#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
#define SpriteResourceCollection_Add sub_020090AC
#define SpriteResourceCollection_AddPalette sub_02008FEC
#define SpriteResourceCollection_AddTiles sub_02008F34
/* LoadResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "poffin_sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"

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
#define FWD_NEED_GF_AssertFail
#include "notwin/fwd_decls_dp.h"
void InitSprites(PoffinSpriteManager *spriteMan);
void FreeResources(PoffinSpriteManager *spriteMan);
s16 GetAvailableIndex(PoffinSpriteManager *spriteMan, u8 flavor);

void LoadResources(PoffinSpriteManager *spriteMan)
{
    SpriteResourceList *resourceList = spriteMan->unownedResources[SPRITE_RESOURCE_CHAR];
    resourceList->resources[0] = SpriteResourceCollection_AddTiles(
        spriteMan->ownedResources[SPRITE_RESOURCE_CHAR],
        88,
        0,
        FALSE,
        0xe000,
        spriteMan->vramType,
        spriteMan->heapID);

    GF_ASSERT(resourceList->resources[0] != NULL);

    switch (spriteMan->transferType) {
    case 1:
        SpriteTransfer_RequestCharAtEnd(resourceList->resources[0]);
        break;
    case 2:
        SpriteTransfer_RequestCharAtEndWithHardwareMappingType(resourceList->resources[0]);
        break;
    case 0:
    default:
        SpriteTransfer_RequestChar(resourceList->resources[0]);
        break;
    }

    for (int i = 0; i < 2; i++) {
        resourceList = spriteMan->unownedResources[2 + i];
        resourceList->resources[0] = SpriteResourceCollection_Add(
            spriteMan->ownedResources[2 + i],
            88,
            1 + i,
            FALSE,
            0xe000,
            2 + i,
            spriteMan->heapID);

        GF_ASSERT(resourceList->resources[0] != NULL);
    }

    resourceList = spriteMan->unownedResources[1];

    for (int i = 0; i < spriteMan->numPalettes; i++) {
        resourceList->resources[i] = SpriteResourceCollection_AddPalette(
            spriteMan->ownedResources[SPRITE_RESOURCE_PLTT],
            88,
            3 + 1,
            FALSE,
            0xe000 + i,
            spriteMan->vramType,
            1,
            spriteMan->heapID);

        GF_ASSERT(resourceList->resources[i] != NULL);
        SpriteTransfer_RequestPlttWholeRange(resourceList->resources[i]);
    }
}
