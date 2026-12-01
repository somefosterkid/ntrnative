#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"

#include "overlay_96_sub_bg.h"

typedef enum GFPalSlotOffset GFPalSlotOffset;

void ov96_021EE644(Ov96SubBg *arg0) {
    u8 temp_r4;

    temp_r4 = (u8) arg0->unk_8;
    GfGfxLoader_GXLoadPalFromOpenNarc(arg0->narc, 0xB, GF_PAL_LOCATION_SUB_BGEXT, (GFPalSlotOffset)(0x6000), (GFPalSlotOffset)(0U), arg0->heapId);
    GfGfxLoader_LoadCharDataFromOpenNarc(arg0->narc, temp_r4 + 0xC, arg0->bgConfig, GF_BG_LYR_SUB_3, 0U, 0U, 1, arg0->heapId);
    GfGfxLoader_LoadScrnDataFromOpenNarc(arg0->narc, temp_r4 + 0x16, arg0->bgConfig, GF_BG_LYR_SUB_3, 0U, 0U, 1, arg0->heapId);
}
