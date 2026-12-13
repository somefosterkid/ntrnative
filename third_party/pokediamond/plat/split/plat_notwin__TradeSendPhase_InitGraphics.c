/* TradeSendPhase_InitGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "bg_window.h"
#include "constants/colors.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"
#include "generated/fade_types.h"
#include "graphics.h"
#include "gx_layers.h"
#include "network_icon.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_vramcnt.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void TradeSendPhase_CreateBallSprites(TradeSendPhase *tsPhase);
PokemonSprite *TradeSendPhase_CreatePokemonSprite(TradeSendPhase *tsPhase);
void TradeSendPhase_Init3DScene(TradeSendPhase *tsPhase);

int TradeSendPhase_InitGraphics(TradeSendPhase *tsPhase, int *unused)
{
    static const GXBanks banks = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_23_G,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_32_H,
        GX_VRAM_OBJ_16_F,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_0123_E
    };
    static const GraphicsModes modes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };
    static const BgTemplate bgTemplate1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    static const BgTemplate bgTemplate2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    GXLayers_SetBanks(&banks);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    SetAllGraphicsModes(&modes);

    Bg_InitFromTemplate(tsPhase->bgConfig, BG_LAYER_MAIN_1, &bgTemplate1, 0);
    Bg_InitFromTemplate(tsPhase->bgConfig, BG_LAYER_MAIN_2, &bgTemplate2, 0);
    Bg_InitFromTemplate(tsPhase->bgConfig, BG_LAYER_SUB_2, &bgTemplate2, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    G2_SetBG0Priority(1);

    Bg_FillTilesRange(tsPhase->bgConfig, 1, 0x0, 1, 0);
    Bg_FillTilemapRect(tsPhase->bgConfig, 1, 0x0, 0, 0, 32, 32, 0);
    LoadMessageBoxGraphics(tsPhase->bgConfig, BG_LAYER_MAIN_1, 109, 2, TradeSequence_GetOptionsFrame(tsPhase->sequenceData), HEAP_ID_TRADE_SEQUENCE_PHASE);
    Window_Add(tsPhase->bgConfig, &(tsPhase->window), 1, 2, 19, 27, 4, 1, 1);
    Window_FillTilemap(&(tsPhase->window), 0xf);

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_FONT, 7, 0, 1 * 0x20, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 22, tsPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 21, tsPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 23, 0, 0 * 0x20, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 22, tsPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 21, tsPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 23, 4, 0 * 0x20, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Bg_CopyTilemapBufferToVRAM(tsPhase->bgConfig, 1);
    TradeSendPhase_Init3DScene(tsPhase);

    tsPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    tsPhase->pokemonSprite = TradeSendPhase_CreatePokemonSprite(tsPhase);
    tsPhase->model = Trade3DModel_Load(tsPhase->scene, 0, NARC_INDEX_GRAPHIC__DEMO_TRADE, 27, 0, 147456 + 4294928384, 245760 + 227328, 0);

    VecFx16 vecFx = { 0x0, 0xf000, 0x0 };
    Trade3DModel_SetRotation(tsPhase->model, &vecFx);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
    TradeSendPhase_CreateBallSprites(tsPhase);

    G2_BlendNone();

    NetworkIcon_Init();
    NetworkIcon_CreateOnSubScreen(1, HEAP_ID_TRADE_SEQUENCE);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    return 1;
}
