#include "global.h"

#include "sprite.h"
#include "sprite_resources_header.h"

#include "overlay_02_fly_landing.h"

#include "constants/heap.h"

Sprite *ov02_02248C10(FlyResources *flyResources, const VecFx32 *position, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animResourceID, int headerPriority, int listPriority);
void ov02_02248C98(Sprite *param0, VecFx32 *param1);

Sprite *ov02_02248C10(FlyResources *flyResources, const VecFx32 *position, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animResourceID, int headerPriority, int listPriority) {
    SpriteResourcesHeader resourceHeader;
    SimpleSpriteTemplate spriteListTemplate;
    Sprite *sprite;

    if (animResourceID == flyResources->resource4ID) {
        animResourceID = -1;
    }

    CreateSpriteResourcesHeader(
        &resourceHeader,
        charResourceID,
        paletteResourceID,
        cellResourceID,
        animResourceID,
        -1,
        -1,
        0,
        headerPriority,
        flyResources->charLocation,
        flyResources->paletteLocation,
        flyResources->cellLocation,
        flyResources->animLocation,
        0L,
        0L);

    spriteListTemplate.spriteList = flyResources->spriteList;
    spriteListTemplate.header = &resourceHeader;
    spriteListTemplate.position = *position;
    spriteListTemplate.priority = listPriority;
    spriteListTemplate.whichScreen = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = HEAP_ID_FIELD1;

    sprite = Sprite_Create(&spriteListTemplate);
    ((sprite != 0L) ? (void)0 : GF_AssertFail());

    return sprite;
}

void ov02_02248C98(Sprite *param0, VecFx32 *param1) {
    const VecFx32 *v0 = Sprite_GetMatrixPtr(param0);
    *param1 = *v0;
}
