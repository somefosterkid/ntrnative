/* ov84_021D881C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

#include "../notwin/ov84_021D87B0.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov84_021D881C(UnkStruct_ov84_021D881C *arg0) {
    arg0->unk_1C = 2;
    arg0->unk_00 = 0;
    arg0->unk_18 = 0;
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__ENDING, 0x2AU, arg0->unk_20, arg0->unk_08, 0U, 0U, 0, HEAP_ID_75);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x7F, 0x2BU, arg0->unk_20, arg0->unk_08, 0U, 0U, 0, HEAP_ID_75);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__ENDING, 0x2CU, PAL_LOAD_MAIN_BG, 0U, 0x20U, HEAP_ID_75);
}
