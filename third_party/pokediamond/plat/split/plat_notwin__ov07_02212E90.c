/* ov07_02212E90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "palette.h"

#include "../notwin/ov07_02212E90.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov07_02212E90(UnkStruct_ov07_02212E90 *arg0) {
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x6C, 0U, arg0->unk_0C, 1U, 0U, 0U, 0, arg0->unk_00->unk_24);
    GfGfxLoader_LoadScrnData(NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 4U, arg0->unk_0C, 1U, 0U, 0U, 0, arg0->unk_00->unk_24);
    GfGfxLoader_LoadScrnData(NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 2U, arg0->unk_0C, 2U, 0U, 0U, 0, arg0->unk_00->unk_24);
    GfGfxLoader_LoadScrnData(NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 3U, arg0->unk_0C, 3U, 0U, 0U, 0, arg0->unk_00->unk_24);
    Graphics_LoadPalette(NARC_INDEX_BATTLE__GRAPHIC__VS_DEMO_GRA, 1U, PAL_LOAD_MAIN_BG, 0U, 0U, arg0->unk_00->unk_24);
    PaletteData_LoadBufferFromHardware(arg0->unk_08, PLTTBUF_MAIN_BG, 0U, 0x60U);
    Bg_MaskPalette(1U, 0x18C6U);
}
