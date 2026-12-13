#include "underground_map_transition.h"

#include <nitro.h>

#include "generated/genders.h"

#include "heap.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

#include "notwin/underground_map_transition_dp.h"

extern const char *const sUGMapTransitionCharPaths[];
extern const char *const sUGMapTransitionPlttPaths[];
extern const char sUGMapTransitionCellPath[];
extern const char sUGMapTransitionAnimPath[];
extern const char sUGMapTransitionResdatPath[];

int UndergroundMapTransition_LoadSpriteResource(SpriteResourceCollection *spriteResources, SpriteResourceList **outList, const char *path);
void *AllocAndReadFile(enum HeapID heapID, const char *path);

void UndergroundMapTransition_LoadSpriteResources(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType)
{
    for (int resourceType = SPRITE_RESOURCE_CHAR; resourceType < MAX_SPRITE_RESOURCE_GEN4; resourceType++) {
        spriteData->spriteResourceCollection[resourceType] = SpriteResourceCollection_New(2, resourceType, HEAP_ID_FIELD1);
    }

    spriteData->dummy[SPRITE_RESOURCE_CHAR] = UndergroundMapTransition_LoadSpriteResource(spriteData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], &spriteData->resourceLists[SPRITE_RESOURCE_CHAR], sUGMapTransitionCharPaths[playerGender]);

    for (int i = 0; i < spriteData->resourceLists[SPRITE_RESOURCE_CHAR]->count; i++) {
        SpriteResource_SetVRAMType(spriteData->resourceLists[SPRITE_RESOURCE_CHAR]->resources[i], vramType);
    }

    spriteData->dummy[SPRITE_RESOURCE_PLTT] = UndergroundMapTransition_LoadSpriteResource(spriteData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], &spriteData->resourceLists[SPRITE_RESOURCE_PLTT], sUGMapTransitionPlttPaths[playerGender]);

    for (int i = 0; i < spriteData->resourceLists[SPRITE_RESOURCE_PLTT]->count; i++) {
        SpriteResource_SetVRAMType(spriteData->resourceLists[SPRITE_RESOURCE_PLTT]->resources[i], vramType);
    }

    spriteData->dummy[SPRITE_RESOURCE_CELL] = UndergroundMapTransition_LoadSpriteResource(spriteData->spriteResourceCollection[SPRITE_RESOURCE_CELL], NULL, sUGMapTransitionCellPath);
    spriteData->dummy[SPRITE_RESOURCE_ANIM] = UndergroundMapTransition_LoadSpriteResource(spriteData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, sUGMapTransitionAnimPath);

    SpriteTransfer_RequestCharListAtEnd(spriteData->resourceLists[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttFreeSpaceList(spriteData->resourceLists[SPRITE_RESOURCE_PLTT]);

    void *resdatEntries = AllocAndReadFile(HEAP_ID_FIELD1, sUGMapTransitionResdatPath);
    spriteData->resourceHeaders = SpriteResourcesHeaderList_NewFromResdat(resdatEntries, HEAP_ID_FIELD1, spriteData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], spriteData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], spriteData->spriteResourceCollection[SPRITE_RESOURCE_CELL], spriteData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    Heap_Free(resdatEntries);
}
