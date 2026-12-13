/* ov63_021DA670: no Platinum/HGSS twin (D/P game_opening sprite template helper); types from ov63_game_opening_dp.h */
#include <nitro.h>

#include "notwin/ov63_game_opening_dp.h"

#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"

void ov63_021DA670(int param0, UnkStruct_ov63_021DA6E8 *param1, int param2, AffineSpriteListTemplate *param3, SpriteResourcesHeader *param4)
{
    SpriteResourcesHeader_Init(param4, param0, param0, param0, param0, -1, -1, FALSE, param2, param1->unk_00.resourceCollections[SPRITE_RESOURCE_CHAR], param1->unk_00.resourceCollections[SPRITE_RESOURCE_PLTT], param1->unk_00.resourceCollections[SPRITE_RESOURCE_CELL], param1->unk_00.resourceCollections[SPRITE_RESOURCE_ANIM], NULL, NULL);

    param3->list = param1->unk_00.spriteList;
    param3->resourceData = param4;
    param3->position.x = 0;
    param3->position.y = 0;
    param3->position.z = 0;
    param3->affineScale.x = FX32_ONE;
    param3->affineScale.y = FX32_ONE;
    param3->affineScale.z = FX32_ONE;
    param3->affineZRotation = 0;
    param3->priority = 1;
    param3->vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    param3->heapID = 76;
}
