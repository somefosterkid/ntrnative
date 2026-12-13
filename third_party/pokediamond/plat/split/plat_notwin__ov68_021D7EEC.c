/* BerryTag_LoadBerryGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

#include "../notwin/ov68_021D7EEC.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

u32 BerryTag_GetTiles(u8);
u32 BerryTag_GetPalette(u8);

void BerryTag_LoadBerryGraphics(UnkStruct_ov68_021D7EEC *arg0) {
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x35, BerryTag_GetTiles(arg0->unk_1F8->unk_08), arg0->unk_00, 1U, 1U, 0U, 0, HEAP_ID_36);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__NTAG_GRA, BerryTag_GetPalette(arg0->unk_1F8->unk_08), PAL_LOAD_MAIN_BG, 0x60U, 0x20U, HEAP_ID_36);
}
