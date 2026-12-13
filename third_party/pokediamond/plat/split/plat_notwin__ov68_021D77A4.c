/* ov68_021D77A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/narc.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov68_021D77A4(BgConfig **arg0) {
    s16 *temp_r0;
    s16 *var_r3;
    u32 var_r2;

    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x35, 2U, *arg0, 2U, 0U, 0U, 0, HEAP_ID_36);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__NTAG_GRA, 0U, *arg0, 2U, 0U, 0U, 0, HEAP_ID_36);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__NTAG_GRA, 1U, *arg0, 3U, 0U, 0U, 0, HEAP_ID_36);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__NTAG_GRA, 3U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_36);
    temp_r0 = Heap_Alloc(0x24U, 0x80U);
    for (var_r2 = 0; var_r2 < 0x40U; var_r2++) {
        temp_r0[var_r2] = var_r2 + 0x3001;
    }
    Bg_LoadToTilemapRect(*arg0, 1U, temp_r0, 2U, 5U, 8U, 8U);
    Heap_Free(temp_r0);
    Bg_CopyTilemapBufferToVRAM(*arg0, 1U);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, 0x1E0U, HEAP_ID_36);
}
