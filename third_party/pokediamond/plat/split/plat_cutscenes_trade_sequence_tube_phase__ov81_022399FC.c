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
#include "math_util.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_0202419C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define BG_SCALE_START    1152
#define BG_SCALE_RATE     1
#define BG_SCALE_DURATION 296

#define TUBE_MODEL_SCALE    7168
#define TUBE_MODEL_Y_OFFSET 0xFFFE6800
#define TUBE_CAMERA_ANGLE_X 60384

#define BALL_ORBIT_RADIUS_Z         81920
#define BALL_ORBIT_RADIUS_X         167936
#define BALL_ENTRY_TARGET_Y         (-8 << 12)
#define BALL_ENTRY_DURATION         30
#define BALL_INITIAL_ROTATION_SPEED 16384
#define BALL_TARGET_ROTATION_SPEED  3328

#define BALL_EXIT_Y_ACCEL 512

#define BALL_RETURN_START_Y        (-128 << 12)
#define BALL_RETURN_TARGET_Y       0xFFFEF000
#define BALL_RETURN_ENTRY_DURATION 20
#define BALL_RETURN_SCALE          8192

#define BALL_RETURN_COAST_DURATION          110
#define BALL_RETURN_FINAL_TARGET_Y          (int)0xFFFC5800
#define BALL_RETURN_FINAL_APPROACH_DURATION 53

#define BALL_RETURN_COAST2_DURATION 1
#define BALL_RETURN_EXIT_Y_STEP     131072

#define BG_SCROLL_ACCEL 288
#define BG_SCROLL_MAX   (512 << 12)

#define PARTICLE_ACTIVATE_INTERVAL 12

#define PARTICLE_SCROLL_SPEED 135168
#define SPRITE_RNG_SEED       56182737

typedef struct AxisRotAnimator {
    fx16 currentValue;
    fx16 step;
    fx16 targetValue;
    u16 framesRemaining;
} AxisRotAnimator;

typedef struct BallPathState {
    Trade3DModel *model;
    Trade3DScene *scene;
    VecFx32 orbitCenter;
    VecFx32 currentPos;
    VecFx16 rotation;
    fx32 currentY;
    fx32 yStep;
    fx32 yAccel;
    fx32 unused_34;
    fx32 orbitRadiusX;
    fx32 orbitRadiusZ;
    fx32 orbitRadiusXStep;
    fx32 orbitRadiusZStep;
    fx32 targetOrbitRadiusX;
    fx32 targetOrbitRadiusZ;
    u32 orbitTransitionFrames;
    s16 angleAccum;
    s16 rotationSpeed;
    s16 targetRotationSpeed;
    s16 rotationSpeedStep;
    AxisRotAnimator axisRotAnimators[3];
    u32 rotSpeedTransitionFrames;
    BOOL exitedView;
    BOOL midpointReached;
    int entryFramesRemaining;
} BallPathState;

typedef struct TradeTubePhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int timer;
    SpriteAnimResources animResources;
    Sprite *sprites[20][2];
    u32 rngSeed;
    BgConfig *bgConfig;
    PaletteShimmerEffect *shimmerEffect;
    BOOL shimmerActive;
    BgScaleAnimation *bgScaleAnim;
    volatile BOOL bgScaleAnimDone;
    Trade3DScene *scene;
    Trade3DModel *model;
    BallPathState ballAnim;
    SysTask *task0;
    SysTask *task1;
    BOOL screenSwapPending;
} TradeTubePhase;

typedef struct TubeParticleScrollState {
    SysTask **taskHandle;
    TradeTubePhase *phase;
    BOOL spriteActive[20];
    VecFx32 spritePos[20];
    int activateTimer;
    int nextSpriteToActivate;
} TubeParticleScrollState;

typedef struct TubeBgScrollState {
    TradeTubePhase *phase;
    TubeParticleScrollState particleState;
    BgConfig *bgConfig;
    fx32 mainBgStartOffset;
    fx32 subBgStartOffset;
    fx32 scrollAccel;
    fx32 totalScrolled;
    SysTask **taskHandle;
    SysTask *particleTask;
} TubeBgScrollState;

typedef struct ModelFadeState {
    fx32 currentValue;
    fx32 step;
    fx32 targetValue;
    int framesRemaining;
    Trade3DModel *model;
} ModelFadeState;

static void TradeTubePhase_Free3DScene(TradeTubePhase *ttPhase);
static void TradeTubePhase_Tick(TradeTubePhase *ttPhase);
static int TradeTubePhase_Setup(TradeTubePhase *ttPhase, int *unused);
static int TradeTubePhase_WaitForAnimation(TradeTubePhase *ttPhase, int *subStepCounter);
static int TradeTubePhase_AnimateBall(TradeTubePhase *ttPhase, int *subStepCounter);
static int TradeTubePhase_Exit(TradeTubePhase *ttPhase, int *subStepCounter);
void TradeTubePhase_InitGraphics(TradeTubePhase *ttPhase);
static void TradeTubePhase_FreeGraphics(TradeTubePhase *ttPhase);
static void TradeTubePhase_Init3DScene(TradeTubePhase *ttPhase);
static void TradeTubePhase_CreateSprites(TradeTubePhase *ttPhase);
static void TradeTubePhase_DeleteSprites(TradeTubePhase *ttPhase);
static void TradeTubePhase_RequestScreenSwap(TradeTubePhase *ttPhase);
static void TradeTubePhase_ScreenSwapTask(SysTask *task, void *param);
static void TubeParticleScrollState_Task(SysTask *task, void *param);
static void TubeParticleScrollState_Stop(SysTask *task);
static void TubeBgScrollState_Start(TradeTubePhase *ttPhase, SysTask **task);
static void TubeBgScrollState_Task(SysTask *task, void *param);
static void TubeBgScrollState_Stop(SysTask *task);
static void ModelFadeState_Start(Trade3DModel *model, int currentValue, int targetValue, int framesRemaining);
static void ModelFadeState_Task(SysTask *task, void *param);
static SysTask *BallPathState_Start(TradeTubePhase *ttPhase);
static void BallPathState_SetRotationSpeed(BallPathState *bpState, fx32 targetSpeed, int duration);
static void BallPathState_SetOrbitRadius(BallPathState *bpState, fx32 targetRadiusX, fx32 targetRadiusZ, int duration);
static void BallPathState_SetAxisRotStep(BallPathState *bpState, int axis, fx32 targetValue, int duration);
static void BallPathState_Tick(BallPathState *bpState);
static void BallPathState_EntryTask(SysTask *task, void *param);
static void BallPathState_ExitTask(SysTask *task, void *param);
static BOOL BallPathState_IsDone(SysTask *task);
static BOOL BallPathState_IsAtMidpoint(SysTask *task);
static void BallPathState_StartReturn(SysTask *task);
static void BallPathState_ReturnApproachTask(SysTask *task, void *param);
static void BallPathState_ReturnCoastTask(SysTask *task, void *param);
static void BallPathState_ReturnFinalApproachTask(SysTask *task, void *param);
static void BallPathState_ReturnCoast2Task(SysTask *task, void *param);
static void BallPathState_ReturnExitTask(SysTask *task, void *param);

void *TradeTubePhase_New(TradeSequenceData *sequenceData);

void TradeTubePhase_Free(void *param);

BOOL TradeTubePhase_Run(void *param, int *state);

void TradeTubePhase_Tick(TradeTubePhase *ttPhase);

int TradeTubePhase_Setup(TradeTubePhase *ttPhase, int *unused);

int TradeTubePhase_WaitForAnimation(TradeTubePhase *ttPhase, int *subStepCounter);

int TradeTubePhase_AnimateBall(TradeTubePhase *ttPhase, int *subStepCounter);

int TradeTubePhase_Exit(TradeTubePhase *ttPhase, int *subStepCounter);

void TradeTubePhase_InitGraphics(TradeTubePhase *ttPhase)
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
    static const BgTemplate template1 = {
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
    static const BgTemplate template2 = {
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
        32,
        96,
        160,
        224,
    };
    u32 backgroundIndex;

    GXLayers_SetBanks(&banks);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    SetAllGraphicsModes(&modes);

    Bg_InitFromTemplate(ttPhase->bgConfig, BG_LAYER_MAIN_2, &template1, 1);
    Bg_InitFromTemplate(ttPhase->bgConfig, BG_LAYER_SUB_2, &template1, 1);

    OSIntrMode savedInterrupts = OS_DisableInterrupts();

    Bg_InitFromTemplate(ttPhase->bgConfig, BG_LAYER_MAIN_3, &template2, 2);
    Bg_InitFromTemplate(ttPhase->bgConfig, BG_LAYER_SUB_3, &template2, 2);

    OS_RestoreInterrupts(savedInterrupts);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 2, ttPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 2, ttPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 0, ttPhase->bgConfig, 2, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 0, ttPhase->bgConfig, 6, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    backgroundIndex = TradeSequence_GetBackground(ttPhase->sequenceData);

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 3, 0, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__DEMO_TRADE, 3, 4, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, 3, 0, sPaletteOffsets[backgroundIndex], 0x20, 0x40, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, 3, 4, sPaletteOffsets[backgroundIndex], 0x20, 0x40, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 5, ttPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, 5, ttPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 4, ttPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, 4, ttPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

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

    Bg_SetOffset(ttPhase->bgConfig, BG_LAYER_SUB_2, 3, -256);
    Bg_ToggleLayer(BG_LAYER_SUB_3, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
    Bg_SetOffset(ttPhase->bgConfig, BG_LAYER_MAIN_3, 3, 0);

    ttPhase->shimmerEffect = PaletteShimmerEffect_New(&(ttPhase->shimmerActive), 1);
    ttPhase->bgScaleAnim = BgScaleAnimation_New(ttPhase->bgConfig, BG_SCALE_START, 0x1000, BG_SCALE_RATE, BG_SCALE_DURATION, 0, &(ttPhase->bgScaleAnimDone));
}

void TradeTubePhase_FreeGraphics(TradeTubePhase *ttPhase);

void TradeTubePhase_Init3DScene(TradeTubePhase *ttPhase);

void TradeTubePhase_Free3DScene(TradeTubePhase *ttPhase);

void TradeTubePhase_CreateSprites(TradeTubePhase *ttPhase);

void TradeTubePhase_DeleteSprites(TradeTubePhase *ttPhase);

void TradeTubePhase_RequestScreenSwap(TradeTubePhase *ttPhase);

void TradeTubePhase_ScreenSwapTask(SysTask *task, void *param);

void TubeParticleScrollState_Start(TradeTubePhase *ttPhase, SysTask **task, TubeParticleScrollState *tpsState);

void TubeParticleScrollState_Task(SysTask *unused, void *param);

void TubeParticleScrollState_Stop(SysTask *task);

void TubeBgScrollState_Start(TradeTubePhase *ttPhase, SysTask **task);

void TubeBgScrollState_Task(SysTask *unused, void *param);

void TubeBgScrollState_Stop(SysTask *task);

void ModelFadeState_Start(Trade3DModel *model, int currentValue, int targetValue, int framesRemaining);

void ModelFadeState_Task(SysTask *task, void *param);

SysTask *BallPathState_Start(TradeTubePhase *ttPhase);

void BallPathState_SetRotationSpeed(BallPathState *bpState, fx32 targetSpeed, int duration);

void BallPathState_SetOrbitRadius(BallPathState *bpState, fx32 targetRadiusX, fx32 targetRadiusZ, int duration);

void BallPathState_SetAxisRotStep(BallPathState *bpState, int axis, fx32 targetValue, int duration);

void BallPathState_Tick(BallPathState *bpState);

void BallPathState_EntryTask(SysTask *task, void *param);

void BallPathState_ExitTask(SysTask *unused, void *param);

BOOL BallPathState_IsDone(SysTask *task);

BOOL BallPathState_IsAtMidpoint(SysTask *task);

void BallPathState_StartReturn(SysTask *task);

void BallPathState_ReturnApproachTask(SysTask *task, void *param);

void BallPathState_ReturnCoastTask(SysTask *task, void *param);

void BallPathState_ReturnFinalApproachTask(SysTask *task, void *param);

void BallPathState_ReturnCoast2Task(SysTask *task, void *param);

void BallPathState_ReturnExitTask(SysTask *unused, void *param);
