/* ov07_02213568: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov07_02213568.h"

void ov07_02213568(UnkStruct_ov07_02213568 *arg0) {
    SpriteSystem_LoadCharResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 5, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0xB808);
    SpriteSystem_LoadCellResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 6, 0, 0xB808);
    SpriteSystem_LoadAnimResObj(arg0->unk_190, arg0->unk_194, NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 7, 0, 0xB808);
}
