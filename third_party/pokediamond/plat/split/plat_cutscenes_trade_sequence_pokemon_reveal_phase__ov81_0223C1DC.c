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
static void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase);
static void TradePokemonRevealPhase_FreeGraphics(TradePokemonRevealPhase *tprPhase);
void TradePokemonRevealPhase_Init3DScene(TradePokemonRevealPhase *tprPhase);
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

void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_FreeGraphics(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_Init3DScene(TradePokemonRevealPhase *tprPhase)
{
    static const GXRgb sEdgeColors[8] = {
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4)
    };

    NNS_G3dInit();

    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_EdgeMarking(1);
    G3X_SetEdgeColorTable(sEdgeColors);
    G3X_SetClearColor(GX_RGB(31, 31, 16), 0, 0x7fff, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    G3_ViewPort(0, 0, 255, 191);

    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    G2_SetBG0Priority(0);

    tprPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    tprPhase->model = Trade3DModel_Load(tprPhase->scene, 0, NARC_INDEX_GRAPHIC__DEMO_TRADE, 27, 0, MODEL_Y_POSITION, 0, 1);

#if defined(SDK_PORT) || defined(NONMATCHING)
CameraAngle cameraAngle __asm__("dp_plat_cutscenes_trade_sequence_pokemon_reveal_phase_cameraAngle") __attribute__((weak));
#else
static CameraAngle cameraAngle;
#endif

    cameraAngle.x = 0;
    cameraAngle.y = 0;
    cameraAngle.z = 0;

    Trade3DScene_SetCameraAngle(tprPhase->scene, &cameraAngle);
    Trade3DScene_ComputeProjection(tprPhase->scene, 1);

    Trade3DModel_SetScale(tprPhase->model, 0x2000);
    Trade3DModel_GetRotation(tprPhase->model, &tprPhase->modelRotation);
}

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
