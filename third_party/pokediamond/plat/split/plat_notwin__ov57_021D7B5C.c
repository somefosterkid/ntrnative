/* TrainerCase_LoadTrainerAppearancePalette: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/heap.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "dpcall/GfGfxLoader_GetPlttData.h"

void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance, NARC *narc) {
    NNSG2dPaletteData *sp0;
    s32 temp_r4;
    void *temp_r5;
    void *temp_r6;

    temp_r6 = GfGfxLoader_GetPlttData((PokedexGraphicData *)0x33, 0x29U, &sp0, HEAP_ID_25);
    temp_r4 = trainerAppearance << 5;
    temp_r5 = sp0->pRawData;
    DC_FlushRange(temp_r5 + temp_r4, 0x20U);
    GXS_LoadBGPltt(temp_r5 + temp_r4, 0x80U, 0x20U);
    Heap_Free(temp_r6);
}
