/* TrainerCase_LoadCasePalette: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/heap.h"
#include "heap.h"
#include "inlines.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "dpcall/GfGfxLoader_GetPlttData.h"

void TrainerCase_LoadCasePalette(s32 arg0) {
    NNSG2dPaletteData *sp0;
    void *var_r4;

    switch (arg0) {                                 /* irregular */
    case 10:
        var_r4 = GfGfxLoader_GetPlttData((PokedexGraphicData *)0x33, 7U, &sp0, HEAP_ID_25);
        break;
    case 11:
        var_r4 = GfGfxLoader_GetPlttData((PokedexGraphicData *)0x33, 8U, &sp0, HEAP_ID_25);
        break;
    default:
        var_r4 = GfGfxLoader_GetPlttData((PokedexGraphicData *)0x33, 9U, &sp0, HEAP_ID_25);
        break;
    }
    DC_FlushRange(sp0->pRawData, 0x20U);
    GX_LoadBGPltt(sp0->pRawData, 0U, 0x20U);
    GXS_LoadBGPltt(sp0->pRawData, 0U, 0x20U);
    Heap_Free(var_r4);
}
