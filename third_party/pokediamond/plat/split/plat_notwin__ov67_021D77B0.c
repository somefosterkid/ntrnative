/* ov67_021D77B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/narc.h"
#include "font.h"
#include "graphics.h"
#include "nitro/mi/memory.h"
#include "trainer_info.h"

#include "../notwin/ov67_021D77B0.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov67_021D77B0(UnkStruct_ov67_021D77B0 *arg0) {
    if (TrainerInfo_Gender(arg0->unk_48) == 0) {
        GfGfxLoader_LoadCharData((PokedexGraphicData *)0x50, 2U, arg0->unk_00, 2U, 0U, 0U, 0, HEAP_ID_42);
        GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__F_NOTE_GRA, 0U, arg0->unk_00, 2U, 0U, 0U, 0, HEAP_ID_42);
        Graphics_LoadPalette(NARC_INDEX_GRAPHIC__F_NOTE_GRA, 4U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_42);
    } else {
        GfGfxLoader_LoadCharData((PokedexGraphicData *)0x50, 3U, arg0->unk_00, 2U, 0U, 0U, 0, HEAP_ID_42);
        GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__F_NOTE_GRA, 1U, arg0->unk_00, 2U, 0U, 0U, 0, HEAP_ID_42);
        Graphics_LoadPalette(NARC_INDEX_GRAPHIC__F_NOTE_GRA, 5U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_42);
    }
    MIi_CpuCopy16(Bg_GetTilemapBuffer(arg0->unk_00, 2U), arg0->unk_5C, 0x800U);
    Bg_LoadTilemapBuffer(arg0->unk_00, 3U, arg0->unk_5C, 0x800U);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, 0x1E0U, HEAP_ID_42);
    Bg_MaskPalette(4U, 0U);
}
