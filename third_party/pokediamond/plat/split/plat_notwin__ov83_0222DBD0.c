/* LoadWirelessIconsGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void LoadWirelessIconsGraphics(BgConfig **arg0) {
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__MYSTERY, 0x29U, PAL_LOAD_MAIN_BG, 0x80U, 0x20U, HEAP_ID_81);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x74, 0x28U, *arg0, 2U, 0x380U, 0x800U, 0, HEAP_ID_81);
}
