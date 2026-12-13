/* ov15_021D97E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "nitro/mi/memory.h"
#include "nitro/os/ARM9/cache.h"
#include "dpcall/GfGfxLoader_GetPlttData.h"

void ov15_021D97E4(s32 arg0) {
    NNSG2dPaletteData *sp8;
    void *temp_r4;

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PMSI, 6U, PAL_LOAD_MAIN_BG, 0U, 0x1C0U, HEAP_ID_35);
    temp_r4 = GfGfxLoader_GetPlttData((PokedexGraphicData *)0x4C, 6U, &sp8, HEAP_ID_35);
    MIi_CpuCopy16(sp8->pRawData, arg0 + 0x70, 0x140U);
    DC_FlushRange(arg0 + 0x70, 0x140U);
    Heap_Free(temp_r4);
}
