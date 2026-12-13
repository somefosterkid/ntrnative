/* ov05_021E3D20: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov05_021E3D20(u32 arg0, u32 arg1, u32 arg2, BgConfig *arg3) {
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__FIELD_ENCOUNTEFFECT, arg2, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_4);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x70, arg1, arg3, 3U, 0U, 0U, 0, HEAP_ID_4);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__FIELD_ENCOUNTEFFECT, arg0, arg3, 3U, 0U, 0U, 0, HEAP_ID_4);
}
