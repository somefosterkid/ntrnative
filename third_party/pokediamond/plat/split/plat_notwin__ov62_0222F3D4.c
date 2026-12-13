/* CapsuleGraphics_LoadBgLayer7Tilemap: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "palette.h"

#include "../notwin/ov62_0222F2C8.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void CapsuleGraphics_LoadBgLayer7Tilemap(UnkStruct_ov62_0222F3D4 *arg0) {
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x5B, 0x10BU, arg0->unk_E4, 7U, 0U, 0U, 1, HEAP_ID_53);
    GfGfxLoader_LoadScrnData(NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, 0x11AU, arg0->unk_E4, 7U, 0U, 0U, 1, HEAP_ID_53);
    PaletteData_LoadBufferFromFileStart(arg0->unk_E8, NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA, 0x11FU, HEAP_ID_53, PLTTBUF_SUB_BG, 0x40U, 0U);
}
