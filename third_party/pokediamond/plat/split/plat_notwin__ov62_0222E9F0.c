/* CapsuleGraphics_LoadCapsuleSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_system.h"

void CapsuleGraphics_LoadCapsuleSprites(SpriteSystem *arg0, SpriteManager *arg1, PaletteData *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, enum NNS_G2D_VRAM_TYPE arg7, enum PaletteBufferID arg8, s32 arg9) {
    SpriteSystem_LoadCharResObj(arg0, arg1, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, arg3, 1, arg7, arg3 + 0x2AF8);
    SpriteSystem_LoadPaletteBuffer(arg2, arg8, arg0, arg1, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, arg4, 0, arg9, arg7, arg4 + 0x2AF8);
    SpriteSystem_LoadCellResObj(arg0, arg1, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, arg5, 1, arg5 + 0x2AF8);
    SpriteSystem_LoadAnimResObj(arg0, arg1, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, arg6, 1, arg6 + 0x2AF8);
}
