/* ov07_02214144: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov07_02213F8C.h"

void ov07_02214144(UnkStruct_ov07_02214144 *arg0) {
    SpriteSystem_LoadCharResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 2, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB811);
    SpriteSystem_LoadPlttResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 8, 0, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB80B);
    SpriteSystem_LoadCellResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 1, 0, 0xB80C);
    SpriteSystem_LoadAnimResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 0, 0, 0xB80C);
}
