/* ov05_021E3E64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

#include "../notwin/ov05_021E3E64.h"

void ov05_021E3E64(UnkStruct_ov05_021E3E64_1 *arg0, UnkStruct_ov05_021E3E64 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 sp2C;

    sp2C = arg2;
    arg1->unk_00 = SpriteResourceCollection_AddTilesFromEx(arg0->unk_12C, (NARC *)0x70, arg4, 0, arg7, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_4, 1);
    arg1->unk_04 = SpriteResourceCollection_AddPalette(arg0->unk_130, NARC_INDEX_GRAPHIC__FIELD_ENCOUNTEFFECT, arg2, 0, arg7, NNS_G2D_VRAM_TYPE_2DMAIN, arg3, HEAP_ID_4);
    arg1->unk_08 = SpriteResourceCollection_Add(arg0->unk_134, NARC_INDEX_GRAPHIC__FIELD_ENCOUNTEFFECT, arg5, 0, arg7, SPRITE_RESOURCE_CELL, HEAP_ID_4);
    arg1->unk_0C = SpriteResourceCollection_Add(arg0->unk_138, NARC_INDEX_GRAPHIC__FIELD_ENCOUNTEFFECT, arg6, 0, arg7, SPRITE_RESOURCE_ANIM, HEAP_ID_4);
    SpriteTransfer_RequestCharAtEnd(arg1->unk_00);
    SpriteResource_ReleaseData(arg1->unk_00);
    SpriteTransfer_RequestPlttFreeSpace(arg1->unk_04);
    SpriteResourcesHeader_Init(&arg1->unk_10, arg7, arg7, arg7, arg7, -1, -1, 0, 0, arg0->unk_12C, arg0->unk_130, arg0->unk_134, arg0->unk_138, NULL, NULL);
}
