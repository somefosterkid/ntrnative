#include "global.h"

#include "gf_gfx_loader.h"
#include "overlay_74_main_menu_util.h"

void ov74_02235DA4(MainMenuUtilManager *utilMan);

void ov74_02235DA4(MainMenuUtilManager *utilMan) {
    GfGfxLoader_GXLoadPal(NARC_a_1_1_3, 0x21, GF_PAL_LOCATION_SUB_BG, GF_PAL_SLOT_8_OFFSET, 0xC0U, utilMan->heapID);
}
