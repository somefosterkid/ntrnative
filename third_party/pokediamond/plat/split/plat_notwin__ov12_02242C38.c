/* ov12_02242C38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

#include "../notwin/ov12_02242C38.h"

void ov12_02242C38(UnkStruct_ov12_02242C38 *arg0) {
    SpriteSystem_LoadCharResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x51, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80EF);
    SpriteSystem_LoadCellResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x50, 1, 0x80EC);
    SpriteSystem_LoadAnimResObj(arg0->unk_28, arg0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x4F, 1, 0x80EC);
}
