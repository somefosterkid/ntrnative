#include "pch/global_pch.h"
#define Font_LoadTextPalette LoadFontPal1
#define Graphics_LoadPalette GfGfxLoader_GXLoadPal
#define Graphics_LoadTilemapToBgLayer GfGfxLoader_LoadScrnData
#define Graphics_LoadTilesToBgLayer GfGfxLoader_LoadCharData
#define LoadMessageBoxGraphics sub_0200CD68
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define Options_Frame Options_GetFrame
#define SaveData_GetOptions Save_PlayerData_GetOptionsAddr
/* ov55_021D7AE0: no Platinum/HGSS twin; hand-decompiled (k2g) */
#include "pch/global_pch.h"
#include <nitro.h>
#include <nnsys.h>

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "render_window.h"
#include "save_player.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D7AE0(UnkStruct_ov55_021D868C *param0)
{
    BgConfig *bgConfig = param0->bgConfig;
    u16 color;

    Graphics_LoadPalette(89, 3, PAL_LOAD_MAIN_BG, 0, 0, HEAP_ID_52);
    Graphics_LoadPalette(89, 3, PAL_LOAD_SUB_BG, 0, 0, HEAP_ID_52);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, 13 * 32, HEAP_ID_52);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, 12 * 32, HEAP_ID_52);

    color = 0x52D8;
    GX_LoadBGPltt(&color, 13 * 32 + 14 * 2, sizeof(color));

    Graphics_LoadTilesToBgLayer(89, 2, bgConfig, 0, 0, 0, 0, HEAP_ID_52);
    Graphics_LoadTilemapToBgLayer(89, 8, bgConfig, 0, 0, 0, 0, HEAP_ID_52);
    Graphics_LoadTilemapToBgLayer(89, 4, param0->bgConfig, 1, 0, 0, 0, HEAP_ID_52);
    Graphics_LoadTilesToBgLayer(89, 10, bgConfig, 4, 0, 0, 0, HEAP_ID_52);
    Graphics_LoadTilemapToBgLayer(89, 11, bgConfig, 4, 0, 0, 0, HEAP_ID_52);

    LoadMessageBoxGraphics(bgConfig, 2, 0x1E2, 10, Options_Frame(SaveData_GetOptions(param0->saveData)), HEAP_ID_52);
    LoadStandardWindowGraphics(bgConfig, 2, 0x1D9, 11, 0, HEAP_ID_52);
}
