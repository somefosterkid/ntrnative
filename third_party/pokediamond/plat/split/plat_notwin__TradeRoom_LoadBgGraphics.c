/* TradeRoom_LoadBgGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "bg_window.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "graphics.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void TradeRoom_LoadTilemapMember(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 unused, u32 size, BOOL compressed, u32 heapID);

void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom) {
    BgConfig *bgConfig = tradeRoom->bgConfig;

    Graphics_LoadPalette(NARC_INDEX_DATA__TRADELIST, 0, 4, 0, PALETTE_SIZE_BYTES * 9, HEAP_ID_TRADE_ROOM);
    Graphics_LoadPalette(NARC_INDEX_DATA__TRADELIST, 0, 0, 0, PALETTE_SIZE_BYTES * 9, HEAP_ID_TRADE_ROOM);
    Bg_MaskPalette(BG_LAYER_MAIN_0, 0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(13), HEAP_ID_TRADE_ROOM);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DATA__TRADELIST, 1, bgConfig, 2, 0, 16 * 18 * TILE_SIZE_4BPP, TRUE, HEAP_ID_TRADE_ROOM);

    TradeRoom_LoadTilemapMember(NARC_INDEX_DATA__TRADELIST, 3, bgConfig, 2, 0, 32 * 24 * 2, 1, HEAP_ID_TRADE_ROOM);

    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__TRADELIST, 4, bgConfig, 3, 0, 32 * 24 * 2, TRUE, HEAP_ID_TRADE_ROOM);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(2), HEAP_ID_TRADE_ROOM);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(3), HEAP_ID_TRADE_ROOM);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DATA__TRADELIST, 2, bgConfig, 5, 0, 16 * 4 * TILE_SIZE_4BPP, TRUE, HEAP_ID_TRADE_ROOM);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__TRADELIST, 5, bgConfig, 5, 0, 32 * 24 * 2, TRUE, HEAP_ID_TRADE_ROOM);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__TRADELIST, 6, bgConfig, 6, 0, 32 * 24 * 2, TRUE, HEAP_ID_TRADE_ROOM);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(2), HEAP_ID_TRADE_ROOM);
    Font_LoadTextPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(3), HEAP_ID_TRADE_ROOM);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);
}
