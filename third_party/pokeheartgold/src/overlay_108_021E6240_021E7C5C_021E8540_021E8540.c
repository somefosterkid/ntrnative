#include "global.h"

#include "constants/heap.h"

#include "error_handling.h"
#include "heap.h"
#include "sprite.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"

#include "overlay_108_ov108sprite_manager.h"

void ov108_021E84F8(Ov108SpriteManager *param_1, s32 param_2, s32 param_3);

ManagedSprite *ov108_021E8540(Ov108SpriteManager *param_1, s32 param_2, s32 param_3, u8 param_4, u8 param_5, u8 param_6, u8 param_7, NNS_G2D_VRAM_TYPE param_8);

ManagedSprite *ov108_021E8540(Ov108SpriteManager *param_1, s32 param_2, s32 param_3, u8 param_4, u8 param_5, u8 param_6, u8 param_7, NNS_G2D_VRAM_TYPE param_8) {
    ManagedSprite *dest;
    float fVar;
    Sprite *pSVar3;
    SpriteTemplate SStack_48;

    dest = Heap_Alloc(param_1->heapID, sizeof(ManagedSprite));
    MI_CpuFill8(dest, 0, sizeof(ManagedSprite));
    dest->spriteResourceHeaderList = Heap_Alloc(param_1->heapID, sizeof(SpriteResourceHeaderList));
    dest->spriteResourceHeaderList->headers = Heap_Alloc(param_1->heapID, sizeof(SpriteResourcesHeader));
    dest->spriteResourcesHeader = dest->spriteResourceHeaderList->headers;
    CreateSpriteResourcesHeader(dest->spriteResourcesHeader, param_6 + 0xe000, 0xe000, 0xe000, 0xe000, -1, -1, 0, param_4, param_1->resMan[0], param_1->resMan[1], param_1->resMan[2], param_1->resMan[3], NULL, NULL);
    if (param_1->altSpriteList != NULL) {
        SStack_48.spriteList = param_1->altSpriteList;
    } else {
        SStack_48.spriteList = param_1->spriteList;
    }
    SStack_48.header = dest->spriteResourcesHeader;
    if (param_2 != 0) {
        fVar = 0.5f + (float)(param_2 << 0xc);
    } else {
        fVar = (float)(param_2 << 0xc) - 0.5f;
    }
    SStack_48.position.x = (fx32)fVar;
    if (param_3 != 0) {
        fVar = 0.5f + (float)(param_3 << 0xc);
    } else {
        fVar = (float)(param_3 << 0xc) - 0.5f;
    }
    SStack_48.position.y = (fx32)fVar;
    SStack_48.position.z = 0;
    if (param_8 == NNS_G2D_VRAM_TYPE_2DSUB) {
        SStack_48.position.y = SStack_48.position.y + 0xc0000;
    }
    SStack_48.scale.x = 0x1000;
    SStack_48.scale.y = 0x1000;
    SStack_48.scale.z = 0x1000;
    SStack_48.rotation = 0;
    SStack_48.drawPriority = (u32)param_5;
    SStack_48.whichScreen = param_8;
    SStack_48.heapID = param_1->heapID;
    ov108_021E84F8(param_1, (u32)param_6, (u32)param_7);
    pSVar3 = Sprite_CreateAffine(&SStack_48);
    dest->sprite = pSVar3;
    if (pSVar3 == NULL) {
        GF_AssertFail();
    }
    return dest;
}
