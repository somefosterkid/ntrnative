/* ov12_02241BA0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "palette.h"

#include "../notwin/ov12_02241BA0.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov12_02241BA0(UnkStruct_ov12_02241BA0 *arg0) {
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x2D, 0x12U, arg0->unk_30, 4U, 0U, 0U, 1, HEAP_ID_24);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 0x13U, arg0->unk_30, 4U, 0U, 0U, 1, HEAP_ID_24);
    PaletteData_LoadBufferFromFileStart(arg0->unk_D0, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 0x21U, HEAP_ID_24, PLTTBUF_SUB_BG, 0U, 0U);
}
