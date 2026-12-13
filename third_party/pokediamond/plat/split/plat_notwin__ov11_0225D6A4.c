/* Indicator_LoadResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

void Indicator_LoadResources(SpriteSystem *arg0, SpriteManager *arg1, PaletteData *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SpriteSystem_LoadPaletteBuffer(arg2, PLTTBUF_SUB_OBJ, arg0, arg1, NARC_INDEX_GRAPHIC__EV_POKESELECT, 0xB, 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, arg4);
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_GRAPHIC__EV_POKESELECT, 0xA, 0, NNS_G2D_VRAM_TYPE_2DSUB, arg3);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_GRAPHIC__EV_POKESELECT, 0xC, 0, arg5);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_GRAPHIC__EV_POKESELECT, 0xD, 0, arg6);
}
