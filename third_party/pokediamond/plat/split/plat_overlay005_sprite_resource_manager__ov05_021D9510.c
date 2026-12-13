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

static BOOL SpriteResourceList_AddResource(SpriteResourceList *resourceList, SpriteResource *resource);
static void SpriteResourceManager_AddResourceByType(SpriteResourceManager *spriteManager, int data, int size, int offset, int resourceType, int id);
static void SpriteResourceManager_LoadResourceByType(SpriteResourceManager *spriteManager, NARC *narc, int memberIdx, BOOL compressed, enum SpriteResourceType type, int id);

void SpriteResourceManager_Init(SpriteResourceManager *spriteManager, const SpriteResourceDataPaths *resourcePaths, u32 maxSprites, enum HeapID heapID);

void SpriteResourceManager_Free(SpriteResourceManager *spriteManager);

Sprite *SpriteResourceManager_CreateSprite(SpriteResourceManager *spriteManager, const SpriteTemplateFromResourceHeader *template)
{
    AffineSpriteListTemplate spriteTemplate;
    VecFx32 defaultScale = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 position;

    position.x = template->x * FX32_ONE;
    position.y = template->y * FX32_ONE;
    position.z = template->z * FX32_ONE;

    spriteTemplate.list = spriteManager->spriteList;
    spriteTemplate.resourceData = &spriteManager->resourceHeaderList->headers[template->resourceHeaderID];
    spriteTemplate.position = position;
    spriteTemplate.affineScale = defaultScale;
    spriteTemplate.affineZRotation = 0;
    spriteTemplate.priority = template->priority;
    spriteTemplate.vramType = template->vramType;
    spriteTemplate.heapID = spriteManager->heapID;

    Sprite *sprite = SpriteList_AddAffine(&spriteTemplate);
    GF_ASSERT(sprite);

    Sprite_SetAnim(sprite, template->animIdx);
    Sprite_SetExplicitPaletteWithOffset(sprite, template->plttIdx);

    return sprite;
}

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
