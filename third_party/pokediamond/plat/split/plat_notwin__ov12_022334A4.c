/* ov12_022334A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_system.h"

void ov12_022334A4(SpriteSystem *arg0, SpriteManager *arg1) {
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x2D, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0x80FA);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x2E, 1, 0x80F5);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x2F, 1, 0x80F5);
}
