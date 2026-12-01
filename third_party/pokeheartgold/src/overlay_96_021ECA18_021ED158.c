#include "global.h"

#include "gf_gfx_loader.h"
#include "overlay_96_fall_sprites.h"

void ov96_021ED158(Ov96FallSprites *arg0, s32 arg1);

void ov96_021ED158(Ov96FallSprites *arg0, s32 arg1) {
    arg0->enabled = arg1;
    GfGfxLoader_GXLoadPal(NARC_a_1_5_4, 0xC, GF_PAL_LOCATION_MAIN_OBJ, GF_PAL_SLOT_11_OFFSET, 0x20U, arg0->heapId);
}
