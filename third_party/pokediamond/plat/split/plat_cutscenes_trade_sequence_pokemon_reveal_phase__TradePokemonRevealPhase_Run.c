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

BOOL TradePokemonRevealPhase_Run(void *param, int *state)
{
    static int (*const sStepFuncs[])(TradePokemonRevealPhase *, int *) = {
        TradePokemonRevealPhase_Setup,
        TradePokemonRevealPhase_Animate,
        TradePokemonRevealPhase_Exit
    };

    TradePokemonRevealPhase *tprPhase = param;

    if ((*state) < NELEMS(sStepFuncs)) {
        if (sStepFuncs[*state](tprPhase, &(tprPhase->subStepCounter))) {
            (*state)++;
            tprPhase->subStepCounter = 0;
        }

        TradePokemonRevealPhase_Tick(tprPhase);

        return FALSE;
    }

    return TRUE;
}

void TradePokemonRevealPhase_Tick(TradePokemonRevealPhase *tprPhase);

int TradePokemonRevealPhase_Setup(TradePokemonRevealPhase *tprPhase, int *unused);

int TradePokemonRevealPhase_Animate(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

int TradePokemonRevealPhase_Exit(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase);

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
