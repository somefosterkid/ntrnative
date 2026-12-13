/* TradeRoom_RestoreScreenAfterSummary: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "font.h"
#include "game_options.h"
#include "gx_layers.h"
#include "nitro/gx/gx.h"
#include "render_window.h"
#include "sprite.h"
#include "system.h"

void TradeRoom_ConfigureVRAMBanks(void);
void TradeRoom_CreateSprites(TradeRoom *tradeRoom);
void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);
void TradeRoom_InitBackgrounds(BgConfig *bgConfig);
void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom);
void TradeRoom_InitTransferSystems(void);
void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom);
void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);
void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom);
void TradeRoom_VBlankCallback(void *param);

void TradeRoom_RestoreScreenAfterSummary(TradeRoom *tradeRoom) {
    TradeRoom_ConfigureVRAMBanks();
    TradeRoom_InitBackgrounds(tradeRoom->bgConfig);
    TradeRoom_LoadBgGraphics(tradeRoom);
    TradeRoom_DisplayPartyNicknames(tradeRoom);
    TradeRoom_PrintHeaderLabels(tradeRoom);

    LoadMessageBoxGraphics(tradeRoom->bgConfig, BG_LAYER_MAIN_0, 512 - (9 + (18 + 12)), 10, Options_Frame(tradeRoom->args->options), HEAP_ID_TRADE_ROOM);
    LoadStandardWindowGraphics(tradeRoom->bgConfig, BG_LAYER_MAIN_0, 512 - 9, 11, 0, HEAP_ID_TRADE_ROOM);

    TradeRoom_PrintMessage(&tradeRoom->windows[21], 15, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);

    Bg_ToggleLayer(BG_LAYER_SUB_0, 1);
    Bg_ToggleLayer(BG_LAYER_SUB_1, 1);
    Bg_ToggleLayer(BG_LAYER_SUB_2, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    Bg_ToggleLayer(BG_LAYER_MAIN_0, 1);
    Bg_ToggleLayer(BG_LAYER_MAIN_1, 1);
    Bg_ToggleLayer(BG_LAYER_MAIN_2, 1);
    Bg_ToggleLayer(BG_LAYER_MAIN_3, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

    TradeRoom_InitTransferSystems();
    TradeRoom_InitSpriteRendering(tradeRoom);
    TradeRoom_CreateSprites(tradeRoom);
    TradeRoom_LoadPartyIconSprites(tradeRoom->playerParty, 0, tradeRoom);
    TradeRoom_LoadPartyIconSprites(tradeRoom->partnerParty, MAX_PARTY_SIZE, tradeRoom);

    Sprite_SetDrawFlag(tradeRoom->cursorSprites[0], TRUE);
    Sprite_SetDrawFlag(tradeRoom->cursorSprites[1], TRUE);
    SetVBlankCallback(TradeRoom_VBlankCallback, tradeRoom);
}
