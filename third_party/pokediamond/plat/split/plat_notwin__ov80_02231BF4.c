/* ov80_02231BF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/narc.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "render_window.h"

#include "../notwin/ov80_02231BF4.h"

void ov80_02231BF4(UnkStruct_ov80_02231BF4 *arg0) {
    BgConfig *temp_r4;

    temp_r4 = arg0->unk_04;
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__WORLDTRADE, 2U, PAL_LOAD_MAIN_BG, 0U, 0x60U, HEAP_ID_62);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__WORLDTRADE, 5U, PAL_LOAD_SUB_BG, 0U, 0x100U, HEAP_ID_62);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, 0x1A0U, HEAP_ID_62);
    LoadMessageBoxGraphics(temp_r4, 0U, 1U, 0xAU, Options_Frame(arg0->unk_00->unk_24), 0x3EU);
    LoadStandardWindowGraphics(temp_r4, 0U, 0x1FU, 0xBU, 0U, 0x3EU);
    PokedexGraphics_LoadGraphicNarcCharacterData((PokedexGraphicData *)0x68, 0xCU, temp_r4, 1U, 0U, 0xA00U, 1, HEAP_ID_62);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__WORLDTRADE, 0x18U, temp_r4, 1U, 0U, 0x600U, 1, HEAP_ID_62);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__WORLDTRADE, 0x1DU, temp_r4, 2U, 0U, 0x600U, 1, HEAP_ID_62);
}
