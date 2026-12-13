/* ov07_0221301C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov07_0221301C.h"

void ov07_0221301C(UnkStruct_ov07_0221301C *arg0) {
    SpriteSystem_LoadCharResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x90, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB807);
    SpriteSystem_LoadPlttResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 8, 0, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB807);
    SpriteSystem_LoadCellResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x8F, 1, 0xB807);
    SpriteSystem_LoadAnimResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x91, 1, 0xB807);
}
