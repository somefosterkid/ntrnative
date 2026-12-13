/* sub_02077FE8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld7-hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "render_window.h"

#include "../notwin/sub_02077FE8.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void sub_02077FE8(UnkStruct_sub_02077FE8 *arg0)
{
    struct BgConfig *temp_r4;

    temp_r4 = arg0->unk_160;
    Graphics_LoadPalette(0x1F, 0, PAL_LOAD_MAIN_BG, 0, 0x60, HEAP_ID_18);
    Graphics_LoadPalette(0xC, 0xC, PAL_LOAD_SUB_BG, 0, 0x20, HEAP_ID_18);
    Bg_MaskPalette(4, 0);
    GfGfxLoader_LoadCharData(0x1F, 2, temp_r4, 2, 0, 0x2000, 1, HEAP_ID_18);
    GfGfxLoader_LoadScrnData(0x1F, 4, temp_r4, 2, 0, 0x600, 1, HEAP_ID_18);
    GfGfxLoader_LoadCharData(0x1F, 2, temp_r4, 1, 0, 0x2000, 1, HEAP_ID_18);
    GfGfxLoader_LoadScrnData(0x1F, 6, temp_r4, 1, 0, 0x380, 1, HEAP_ID_18);
    GfGfxLoader_LoadScrnData(0x1F, 7, temp_r4, 0, 0, 0x380, 1, HEAP_ID_18);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, 0x180, HEAP_ID_18);
    LoadMessageBoxGraphics(arg0->unk_160, 4, 0x100, 0xA, (u8)Options_Frame(arg0->unk_18), 0x12);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, 0x180, HEAP_ID_18);
    arg0->unk_4AC = Graphics_GetCharData(0x1F, 0x10, 1, &arg0->unk_4B0, HEAP_ID_18);
}
