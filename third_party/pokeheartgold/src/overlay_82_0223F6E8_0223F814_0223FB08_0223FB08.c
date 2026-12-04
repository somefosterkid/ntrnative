#include "global.h"

#include "sprite.h"
#include "unk_0200A090.h"
#include "sprite_resources_header.h"
#include "overlay_41_sprite_resource_collection.h"
#include "g2d_renderer.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"














typedef struct BattleHallAppSpriteManager {
    SpriteList *spriteList;
    G2dRenderer renderer;
    GF_2DGfxResMan *resourceCollection[4];
    SpriteResource *resources[2][4];
} BattleHallAppSpriteManager;

Sprite *ov82_0223FB08(BattleHallAppSpriteManager *spriteMan, u32 resourceID, u32 animID, u32 priority, u8 onSubScreen);

Sprite *ov82_0223FB08(BattleHallAppSpriteManager *spriteMan, u32 resourceID, u32 animID, u32 priority, u8 onSubScreen) {
    SpriteResourcesHeader resourceHeader;
    CreateSpriteResourcesHeader(&resourceHeader, resourceID, resourceID, resourceID, resourceID, -1, -1, FALSE, 1, spriteMan->resourceCollection[GF_GFX_RES_TYPE_CHAR], spriteMan->resourceCollection[GF_GFX_RES_TYPE_PLTT], spriteMan->resourceCollection[GF_GFX_RES_TYPE_CELL], spriteMan->resourceCollection[GF_GFX_RES_TYPE_ANIM], NULL, NULL);

    SpriteTemplate spriteTemplate;

    spriteTemplate.spriteList = spriteMan->spriteList;
    spriteTemplate.header = &resourceHeader;

    spriteTemplate.position.x = 0;
    spriteTemplate.position.y = 0;
    spriteTemplate.position.z = 0;
    spriteTemplate.scale.x = FX32_ONE;
    spriteTemplate.scale.y = FX32_ONE;
    spriteTemplate.scale.z = FX32_ONE;
    spriteTemplate.rotation = 0;
    spriteTemplate.drawPriority = priority;

    if (!onSubScreen) {
        spriteTemplate.whichScreen = NNS_G2D_VRAM_TYPE_2DMAIN;
    } else {
        spriteTemplate.whichScreen = NNS_G2D_VRAM_TYPE_2DSUB;
    }

    spriteTemplate.heapID = HEAP_ID_105;

    if (onSubScreen == TRUE) {
        spriteTemplate.position.y += FX32_CONST(192);
    }

    Sprite *sprite = Sprite_CreateAffine(&spriteTemplate);

    Sprite_SetAnimActiveFlag(sprite, TRUE);
    Sprite_SetAnimSpeed(sprite, FX32_ONE);
    Sprite_SetAnimCtrlSeq(sprite, animID);

    return sprite;
}
