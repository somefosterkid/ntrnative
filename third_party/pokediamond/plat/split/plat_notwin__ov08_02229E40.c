/* ov08_02229E40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"
#include "sprite_util.h"

#include "../notwin/ov08_02229E40.h"

s32 ov08_022281DC(s32, s32);

void ov08_02229E40(UnkStruct_ov08_02229E40 *arg0) {
    SpriteResourceCapacities sp1C;
    s32 sp18;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r7;
    s32 i;

    SpriteSystem_InitSprites(arg0->unk_AC, arg0->unk_2C, 0xA);
    if (arg0->unk_A8 == 0) {
        SetSubScreenViewRect(SpriteSystem_GetRenderer(arg0->unk_AC), 0, 0x110000);
    }
    for (i = 0; i < 6; i++) {
        sp1C.asArray[i] = 0xA;
    }
    sp1C.asArray[4] = 0;
    sp1C.asArray[5] = 0;
    SpriteSystem_InitManagerWithCapacities(arg0->unk_AC, arg0->unk_2C, &sp1C);
    temp_r6 = ov08_022281DC(arg0->unk_A0, 0);
    temp_r4 = ov08_022281DC(arg0->unk_A0, 1);
    temp_r7 = ov08_022281DC(arg0->unk_A0, 2);
    sp18 = ov08_022281DC(arg0->unk_A0, 3);
    SpriteSystem_LoadCharResObj(arg0->unk_AC, arg0->unk_2C, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r6, 1, NNS_G2D_VRAM_TYPE_2DMAIN, arg0->unk_9C + 0x1770);
    SpriteSystem_LoadPaletteBuffer(arg0->unk_B0, PLTTBUF_MAIN_OBJ, arg0->unk_AC, arg0->unk_2C, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r4, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, arg0->unk_9C + 0x1770);
    SpriteSystem_LoadCellResObj(arg0->unk_AC, arg0->unk_2C, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r7, 1, arg0->unk_9C + 0x1770);
    SpriteSystem_LoadAnimResObj(arg0->unk_AC, arg0->unk_2C, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, sp18, 1, arg0->unk_9C + 0x1770);
}
