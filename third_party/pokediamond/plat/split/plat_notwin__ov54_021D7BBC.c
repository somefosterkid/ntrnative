/* ov54_021D7BBC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "inlines.h"
#include "message.h"
#include "nitro/fx/fx_const.h"
#include "nnsys/g2d/g2d_Image.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "overlay059/struct_ov59_021D30E0.h"
#include "render_oam.h"
#include "savedata.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_template.h"
#include "struct_defs/struct_0203DE34.h"
#include "sys_task_manager.h"

#include "../notwin/ov54_021D7BBC.h"

void ov54_021D7BBC(UnkStruct_ov54_021D74E0 *param0)
{
    int i;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_51);

    param0->unk_50 = SpriteList_InitRendering(0x1E, &param0->unk_54, HEAP_ID_51);
    SetSubScreenViewRect(&param0->unk_54, 0, FX32_ONE * 256);

    for (i = 0; i < 4; i++) {
        param0->unk_17C[i] = SpriteResourceCollection_New(3, i, HEAP_ID_51);
    }

    param0->unk_1AC = SpriteResourceCollection_AddTiles(param0->unk_17C[0], NARC_INDEX_GRAPHIC__RECORD, 0xC, 1, 2, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_51);
    param0->unk_1B0 = SpriteResourceCollection_AddPalette(param0->unk_17C[1], NARC_INDEX_GRAPHIC__RECORD, 1, 0, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 0xF, HEAP_ID_51);
    param0->unk_1B4 = SpriteResourceCollection_Add(param0->unk_17C[2], NARC_INDEX_GRAPHIC__RECORD, 0xD, 1, 2, SPRITE_RESOURCE_CELL, HEAP_ID_51);
    param0->unk_1B8 = SpriteResourceCollection_Add(param0->unk_17C[3], NARC_INDEX_GRAPHIC__RECORD, 0xE, 1, 2, SPRITE_RESOURCE_ANIM, HEAP_ID_51);

    SpriteTransfer_RequestChar(param0->unk_1AC);
    SpriteTransfer_RequestPlttWholeRange(param0->unk_1B0);
}
