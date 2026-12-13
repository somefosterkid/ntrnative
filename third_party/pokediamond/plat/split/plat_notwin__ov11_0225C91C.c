/* ov11_0225C91C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

void ov11_0225C91C(SpriteSystem *arg0, SpriteManager *arg1, PaletteData *arg2) {
    SpriteSystem_LoadPaletteBuffer(arg2, PLTTBUF_MAIN_OBJ, arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x4A, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x4E41);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x114, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x4FB9);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x115, 1, 0x4FB3);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x116, 1, 0x4FA8);
}
