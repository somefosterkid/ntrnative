/* ov11_02256C08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

#include "../notwin/ov11_02256C08.h"

void *ov11_02257FC0(u8);

void ov11_02256C08(SpriteSystem *arg0, SpriteManager *arg1, PaletteData *arg2, s32 arg3) {
    UnkStruct_ov11_02256C08 *temp_r0;

    temp_r0 = ov11_02257FC0(arg3);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r0->unk_14, 1, NNS_G2D_VRAM_TYPE_2DMAIN, temp_r0->unk_14);
    SpriteSystem_LoadPaletteBuffer(arg2, PLTTBUF_MAIN_OBJ, arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x23, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x4E26);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r0->unk_1C, 1, temp_r0->unk_1C);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, temp_r0->unk_20, 1, temp_r0->unk_20);
    SpriteSystem_LoadPaletteBuffer(arg2, PLTTBUF_MAIN_OBJ, arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x23, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x4E27);
    if ((u32)(arg3 - 6) <= 1U) {
        SpriteSystem_LoadPaletteBuffer(arg2, PLTTBUF_MAIN_OBJ, arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x2D, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x4E28);
    }
}
