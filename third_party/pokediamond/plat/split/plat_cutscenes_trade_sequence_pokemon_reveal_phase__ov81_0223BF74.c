#include <nitro.h>
#include <string.h>

#include "cutscenes/trade_sequence/3d_scene.h"
#include "cutscenes/trade_sequence/main.h"

#include "bg_window.h"
#include "camera.h"
#include "enums.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_0202419C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define MAIN_BG2_START_Y -384

#define MAIN_BG2_END_Y    0
#define BG_SLIDE_DURATION 40

#define SUB_BG2_START_Y -192

#define SUB_BG2_END_Y 192

#define MODEL_Y_POSITION (140 << FX32_SHIFT)

#define MODEL_SLIDE_TARGET_Y 204800
#define MODEL_SLIDE_DURATION 16

#define BG_SCALE_END          1024
#define BG_SCALE_RATE         1
#define BG_SCALE_ACCELERATION 296

typedef struct TradePokemonRevealPhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int timer;
    BgConfig *bgConfig;
    PaletteShimmerEffect *shimmerEffect;
    BOOL shimmerActive;
    BgScaleAnimation *bgScaleAnim;
    volatile BOOL bgScaleAnimDone;
    Trade3DScene *scene;
    Trade3DModel *model;
    VecFx16 modelRotation;
    SysTask *task0;
    SysTask *task1;
    SysTask *task2;
} TradePokemonRevealPhase;

typedef struct BgSlideState {
    TradePokemonRevealPhase *phase;
    BgConfig *bgConfig;
    int framesRemaining;
    fx32 mainBgOffset;
    fx32 subBgOffset;
    fx32 offsetStep;
    fx32 unused_18;
    SysTask **taskHandle;
    SysTask *unused_20;
} BgSlideState;

typedef struct ModelSlideState {
    SysTask **taskHandle;
    int framesRemaining;
    Trade3DModel *model;
    VecFx32 position;
    fx32 yStep;
} ModelSlideState;

typedef struct ModelFadeState {
    SysTask **taskHandle;
    fx32 currentValue;
    fx32 step;
    fx32 targetValue;
    int framesRemaining;
    Trade3DModel *model;
} ModelFadeState;

static void TradePokemonRevealPhase_Tick(TradePokemonRevealPhase *tprPhase);
static int TradePokemonRevealPhase_Setup(TradePokemonRevealPhase *tprPhase, int *unused);
static int TradePokemonRevealPhase_Animate(TradePokemonRevealPhase *tprPhase, int *subStepCounter);
static int TradePokemonRevealPhase_Exit(TradePokemonRevealPhase *tprPhase, int *subStepCounter);
void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase);
static void TradePokemonRevealPhase_FreeGraphics(TradePokemonRevealPhase *tprPhase);
static void TradePokemonRevealPhase_Init3DScene(TradePokemonRevealPhase *tprPhase);
static void TradePokemonRevealPhase_Free3DScene(TradePokemonRevealPhase *tprPhase);
static void BgSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task);
static void BgSlideState_Task(SysTask *task, void *param);
static void BgSlideState_Free(SysTask *task);
static void ModelSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task);
static void ModelSlideState_Task(SysTask *task, void *param);
static void ModelSlideState_Free(SysTask *task);
static void ModelFadeState_Start(Trade3DModel *model, int startValue, int targetValue, int duration, SysTask **task);
static void ModelFadeState_Task(SysTask *task, void *param);
static void ModelFadeState_Free(SysTask *task);

void *TradePokemonRevealPhase_New(TradeSequenceData *sequenceData);

void TradePokemonRevealPhase_Free(void *param);

BOOL TradePokemonRevealPhase_Run(void *param, int *state);

void TradePokemonRevealPhase_Tick(TradePokemonRevealPhase *tprPhase);

int TradePokemonRevealPhase_Setup(TradePokemonRevealPhase *tprPhase, int *unused);

int TradePokemonRevealPhase_Animate(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

int TradePokemonRevealPhase_Exit(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase)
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
        GX_BGMODE_4,
        GX_BGMODE_4,
        GX_BG0_AS_3D
    };
    static const BgTemplate bgTemplate1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_1024x1024,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0xb000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 1,
        .mosaic = FALSE,
    };
    static const BgTemplate bgTemplate2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 1,
        .mosaic = FALSE,
    };
    static const u16 sPaletteOffsets[] = {
        0x20,
        0x60,
        0xa0,
        0xe0,
    };
    u32 background;

    GXLayers_SetBanks(&banks);
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    SetAllGraphicsModes(&modes);
    Bg_InitFromTemplate(tprPhase->bgConfig, BG_LAYER_MAIN_2, &bgTemplate1, 1);
    Bg_InitFromTemplate(tprPhase->bgConfig, BG_LAYER_SUB_2, &bgTemplate1, 1);

    OSIntrMode savedInterrupts = OS_DisableInterrupts();

    Bg_InitFromTemplate(tprPhase->bgConfig, BG_LAYER_MAIN_3, &bgTemplate2, 2);
    Bg_InitFromTemplate(tprPhase->bgConfig, BG_LAYER_SUB_3, &bgTemplate2, 2);

    OS_RestoreInterrupts(savedInterrupts);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 2, tprPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 2, tprPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 1, tprPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 1, tprPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    background = TradeSequence_GetBackground(tprPhase->sequenceData);

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 3, 0, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 3, 4, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, 3, 0, sPaletteOffsets[background], 0x20, 0x40, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, 3, 4, sPaletteOffsets[background], 0x20, 0x40, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 5, tprPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 5, tprPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 4, tprPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 4, tprPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    u8 *clearBuf = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, 96);

    if (clearBuf) {
        MI_CpuClear32(clearBuf, 96);
        DC_FlushRange(clearBuf, 96);

        GX_BeginLoadBGExtPltt();
        GXS_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(clearBuf, 0x6000, 96);
        GXS_LoadBGExtPltt(clearBuf, 0x6000, 96);
        GX_EndLoadBGExtPltt();
        GXS_EndLoadBGExtPltt();

        Heap_Free(clearBuf);
    }

    Bg_SetOffset(tprPhase->bgConfig, BG_LAYER_MAIN_2, 3, MAIN_BG2_START_Y);
    Bg_SetOffset(tprPhase->bgConfig, BG_LAYER_SUB_2, 3, SUB_BG2_START_Y);
    Bg_SetOffset(tprPhase->bgConfig, BG_LAYER_MAIN_3, 3, 67);

    Bg_ToggleLayer(BG_LAYER_SUB_3, 0);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

void TradePokemonRevealPhase_FreeGraphics(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_Init3DScene(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_Free3DScene(TradePokemonRevealPhase *tprPhase);

void BgSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task);

void BgSlideState_Task(SysTask *task, void *param);

void BgSlideState_Free(SysTask *task);

void ModelSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task);

void ModelSlideState_Task(SysTask *task, void *param);

void ModelSlideState_Free(SysTask *task);

void ModelFadeState_Start(Trade3DModel *model, int startValue, int targetValue, int duration, SysTask **task);

void ModelFadeState_Task(SysTask *task, void *param);

void ModelFadeState_Free(SysTask *task);
