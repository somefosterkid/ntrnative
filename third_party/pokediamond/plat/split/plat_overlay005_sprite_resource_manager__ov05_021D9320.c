#include "overlay005/sprite_resource_manager.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"

BOOL SpriteResourceList_AddResource(SpriteResourceList *resourceList, SpriteResource *resource);
void SpriteResourceManager_AddResourceByType(SpriteResourceManager *spriteManager, int data, int size, int offset, int resourceType, int id);
static void SpriteResourceManager_LoadResourceByType(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, enum SpriteResourceType type, int id);

void SpriteResourceManager_Init(SpriteResourceManager *spriteManager, const SpriteResourceDataPaths *resourcePaths, u32 maxSprites, enum HeapID heapID)
{
    SpriteResourceTable *resourceTable;
    void *fileData;
    u32 resourceCount;
    u32 resourceTypeIndex;

    spriteManager->spriteList = SpriteList_InitRendering(maxSprites, &spriteManager->renderer, heapID);
    spriteManager->heapID = heapID;

    if (resourcePaths->asStruct.mcellResources == NULL) {
        spriteManager->resourceTypeCount = SPRITE_RESOURCE_MAX - 2;
    } else {
        spriteManager->resourceTypeCount = SPRITE_RESOURCE_MAX;
    }

    SpriteResourceTable *resourceTableArray = Heap_Alloc(heapID, SpriteResourceTable_Size() * spriteManager->resourceTypeCount);

    for (resourceTypeIndex = 0; resourceTypeIndex < spriteManager->resourceTypeCount; resourceTypeIndex++) {
        resourceTable = SpriteResourceTable_GetArrayElement(resourceTableArray, resourceTypeIndex);
        fileData = ReadFileToHeap(heapID, resourcePaths->asArray[resourceTypeIndex]);

        SpriteResourceTable_LoadFromBinary(fileData, resourceTable, heapID);
        Heap_Free(fileData);
    }

    for (resourceTypeIndex = 0; resourceTypeIndex < spriteManager->resourceTypeCount; resourceTypeIndex++) {
        resourceTable = SpriteResourceTable_GetArrayElement(resourceTableArray, resourceTypeIndex);
        resourceCount = SpriteResourceTable_GetCount(resourceTable);
        spriteManager->resourceCollections[resourceTypeIndex] = SpriteResourceCollection_New(resourceCount, resourceTypeIndex, heapID);
    }

    for (resourceTypeIndex = 0; resourceTypeIndex < spriteManager->resourceTypeCount; resourceTypeIndex++) {
        resourceTable = SpriteResourceTable_GetArrayElement(resourceTableArray, resourceTypeIndex);
        resourceCount = SpriteResourceTable_GetCount(resourceTable);
        spriteManager->resourceLists[resourceTypeIndex] = SpriteResourceList_New(resourceCount, heapID);
        SpriteResourceCollection_Extend(spriteManager->resourceCollections[resourceTypeIndex], resourceTable, spriteManager->resourceLists[resourceTypeIndex], heapID);
    }

    for (resourceTypeIndex = 0; resourceTypeIndex < spriteManager->resourceTypeCount; resourceTypeIndex++) {
        resourceTable = SpriteResourceTable_GetArrayElement(resourceTableArray, resourceTypeIndex);
        SpriteResourceTable_Clear(resourceTable);
    }

    Heap_Free(resourceTableArray);
    SpriteTransfer_RequestCharListAtEnd(spriteManager->resourceLists[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttFreeSpaceList(spriteManager->resourceLists[SPRITE_RESOURCE_PLTT]);

    fileData = ReadFileToHeap(heapID, resourcePaths->asStruct.spriteTable);
    spriteManager->resourceHeaderList = SpriteResourcesHeaderList_NewFromResdat(fileData, heapID, spriteManager->resourceCollections[SPRITE_RESOURCE_CHAR], spriteManager->resourceCollections[SPRITE_RESOURCE_PLTT], spriteManager->resourceCollections[SPRITE_RESOURCE_CELL], spriteManager->resourceCollections[SPRITE_RESOURCE_ANIM], spriteManager->resourceCollections[SPRITE_RESOURCE_MULTI_CELL], spriteManager->resourceCollections[SPRITE_RESOURCE_MULTI_ANIM]);

    Heap_Free(fileData);
}

void SpriteResourceManager_Free(SpriteResourceManager *spriteManager)
{
    SpriteList_Delete(spriteManager->spriteList);
    SpriteResourcesHeaderList_Free(spriteManager->resourceHeaderList);
    SpriteTransfer_ResetCharTransferList(spriteManager->resourceLists[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransferList(spriteManager->resourceLists[SPRITE_RESOURCE_PLTT]);

    for (u32 resourceTypeIndex = 0; resourceTypeIndex < spriteManager->resourceTypeCount; resourceTypeIndex++) {
        SpriteResourceList_Delete(spriteManager->resourceLists[resourceTypeIndex]);
        SpriteResourceCollection_Delete(spriteManager->resourceCollections[resourceTypeIndex]);
    }
}

Sprite *SpriteResourceManager_CreateSprite(SpriteResourceManager *spriteManager, const SpriteTemplateFromResourceHeader *template);

void SpriteResourceManager_SetCapacities(SpriteResourceManager *spriteManager, SpriteResourceCapacities *capacities, u32 maxElements, enum HeapID heapID);

void SpriteResourceManager_AddPalette(SpriteResourceManager *spriteManager, int data, int size, int offset, int vramType, int paletteIdx, int id);

void SpriteResourceManager_LoadPalette(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, int paletteIdx, int vramType, int id);

void SpriteResourceManager_AddCell(SpriteResourceManager *spriteManager, int data, int size, int offset, int id);

void SpriteResourceManager_LoadCell(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, int id);

void SpriteResourceManager_AddAnimation(SpriteResourceManager *spriteManager, int data, int size, int offset, int id);

void SpriteResourceManager_LoadAnimation(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, int id);

void SpriteResourceManager_AddTiles(SpriteResourceManager *spriteManager, int data, int size, BOOL compressed, int vramType, int id);

void SpriteResourceManager_LoadTiles(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, int vramType, int id);

BOOL SpriteResourceList_AddResource(SpriteResourceList *resourceList, SpriteResource *resource);

void SpriteResourceManager_AddResourceByType(SpriteResourceManager *spriteManager, int data, int size, int offset, int resourceType, int id);

void SpriteResourceManager_LoadResourceByType(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, enum SpriteResourceType type, int id);

ManagedSprite *SpriteResourceManager_CreateManagedSprite(SpriteResourceManager *spriteManager, const SpriteTemplate *template);

void SpriteResourceManager_Cleanup(SpriteResourceManager *spriteManager);
