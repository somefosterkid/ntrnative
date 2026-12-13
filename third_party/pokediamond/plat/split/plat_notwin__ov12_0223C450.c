/* ov12_0223C450: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

void ov12_0223C450(SpriteSystem *arg0, SpriteManager *arg1) {
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3A, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80EB);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3B, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80EC);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3C, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80ED);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3D, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80EE);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3E, 1, 0x80EB);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x3F, 1, 0x80EB);
}
