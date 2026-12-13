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

void *TradePokemonRevealPhase_New(TradeSequenceData *sequenceData);

void TradePokemonRevealPhase_Free(void *param);

BOOL TradePokemonRevealPhase_Run(void *param, int *state);

void TradePokemonRevealPhase_Tick(TradePokemonRevealPhase *tprPhase);

int TradePokemonRevealPhase_Setup(TradePokemonRevealPhase *tprPhase, int *unused);

int TradePokemonRevealPhase_Animate(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

int TradePokemonRevealPhase_Exit(TradePokemonRevealPhase *tprPhase, int *subStepCounter);

void TradePokemonRevealPhase_InitGraphics(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_FreeGraphics(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_Init3DScene(TradePokemonRevealPhase *tprPhase);

void TradePokemonRevealPhase_Free3DScene(TradePokemonRevealPhase *tprPhase)
{
    if (tprPhase->scene) {
        Trade3DScene_Free(tprPhase->scene);
        tprPhase->scene = NULL;
    }
}

void BgSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task)
{
    BgSlideState *bgSlideState = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(BgSlideState));

    if (bgSlideState) {
        bgSlideState->phase = tprPhase;
        bgSlideState->bgConfig = tprPhase->bgConfig;
        bgSlideState->mainBgOffset = MAIN_BG2_START_Y << 12;
        bgSlideState->subBgOffset = SUB_BG2_START_Y << 12;
        bgSlideState->offsetStep = ((MAIN_BG2_END_Y - MAIN_BG2_START_Y) << 12) / BG_SLIDE_DURATION;
        bgSlideState->framesRemaining = BG_SLIDE_DURATION;
        bgSlideState->taskHandle = task;
        *task = SysTask_ExecuteOnVBlank(BgSlideState_Task, bgSlideState, 0);

        if (*task == NULL) {
            Heap_Free(bgSlideState);
        }
    }
}

void BgSlideState_Task(SysTask *task, void *param)
{
    BgSlideState *bgSlideState = param;

    if (bgSlideState->framesRemaining) {
        bgSlideState->mainBgOffset += bgSlideState->offsetStep;
        bgSlideState->subBgOffset += bgSlideState->offsetStep;
        Bg_SetOffset(bgSlideState->bgConfig, BG_LAYER_MAIN_2, 3, bgSlideState->mainBgOffset >> 12);
        Bg_SetOffset(bgSlideState->bgConfig, BG_LAYER_SUB_2, 3, bgSlideState->subBgOffset >> 12);
        bgSlideState->framesRemaining--;
    } else {
        Bg_SetOffset(bgSlideState->bgConfig, BG_LAYER_MAIN_2, 3, MAIN_BG2_END_Y);
        Bg_SetOffset(bgSlideState->bgConfig, BG_LAYER_SUB_2, 3, SUB_BG2_END_Y);
        BgSlideState_Free(task);
    }
}

void BgSlideState_Free(SysTask *task)
{
    if (task) {
        BgSlideState *bgSlideState = SysTask_GetParam(task);

        *(bgSlideState->taskHandle) = NULL;
        DeferredFree_Enqueue(bgSlideState);
        SysTask_Done(task);
    }
}

void ModelSlideState_Start(TradePokemonRevealPhase *tprPhase, SysTask **task)
{
    ModelSlideState *msState = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(ModelSlideState));

    if (msState) {
        msState->taskHandle = task;
        msState->model = tprPhase->model;

        Trade3DModel_GetPosition(msState->model, &msState->position);

        msState->yStep = (MODEL_SLIDE_TARGET_Y - msState->position.y) / MODEL_SLIDE_DURATION;
        msState->framesRemaining = MODEL_SLIDE_DURATION;
        *task = SysTask_Start(ModelSlideState_Task, msState, 0);

        if (*task == NULL) {
            Heap_Free(msState);
        }
    }
}

void ModelSlideState_Task(SysTask *task, void *param)
{
    ModelSlideState *msState = param;

    if (msState->framesRemaining) {
        msState->position.y += msState->yStep;
        Trade3DModel_SetPosition(msState->model, &msState->position);
        msState->framesRemaining--;
    } else {
        msState->position.y = MODEL_SLIDE_TARGET_Y;
        Trade3DModel_SetPosition(msState->model, &msState->position);
        ModelSlideState_Free(task);
    }
}

void ModelSlideState_Free(SysTask *task)
{
    if (task) {
        ModelSlideState *msState = SysTask_GetParam(task);

        *(msState->taskHandle) = NULL;

        Heap_Free(msState);
        SysTask_Done(task);
    }
}

void ModelFadeState_Start(Trade3DModel *model, int startValue, int targetValue, int duration, SysTask **task)
{
    ModelFadeState *mfState = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(ModelFadeState));

    if (mfState) {
        mfState->taskHandle = task;
        mfState->currentValue = startValue << 12;
        mfState->targetValue = targetValue << 12;
        mfState->step = (mfState->targetValue - mfState->currentValue) / duration;
        mfState->framesRemaining = duration;
        mfState->model = model;
        Trade3DModel_SetAlpha(model, startValue);
        *task = SysTask_Start(ModelFadeState_Task, mfState, 0);

        if (*task == NULL) {
            Heap_Free(mfState);
        }
    } else {
        *task = NULL;
    }
}

void ModelFadeState_Task(SysTask *task, void *param)
{
    ModelFadeState *mfState = param;

    if (--(mfState->framesRemaining) > 0) {
        mfState->currentValue += mfState->step;
        Trade3DModel_SetAlpha(mfState->model, mfState->currentValue >> 12);
    } else {
        Trade3DModel_SetAlpha(mfState->model, mfState->targetValue >> 12);
        ModelFadeState_Free(task);
    }
}

void ModelFadeState_Free(SysTask *task)
{
    if (task) {
        ModelFadeState *mfState = SysTask_GetParam(task);

        *(mfState->taskHandle) = NULL;
        Heap_Free(mfState);
        SysTask_Done(task);
    }
}
