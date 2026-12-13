/* ov07_022140BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov07_02213F8C.h"

void ov07_022140BC(UnkStruct_ov07_022140BC *arg0) {
    SpriteSystem_LoadCharResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PST_GRA, 0x40, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB810);
    SpriteSystem_LoadPlttResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PST_GRA, 0x41, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB80A);
    SpriteSystem_LoadCellResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PST_GRA, 0x3F, 0, 0xB80B);
    SpriteSystem_LoadAnimResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PST_GRA, 0x3E, 0, 0xB80B);
}
