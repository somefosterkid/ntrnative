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

void TradePokemonRevealPhase_Tick(TradePokemonRevealPhase *tprPhase)
{
    if (tprPhase->scene) {
        tprPhase->modelRotation.y += 0x1000;

        Trade3DModel_SetRotation(tprPhase->model, &(tprPhase->modelRotation));
        G3X_Reset();
        Trade3DScene_Render(tprPhase->scene);
        G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    }
}

int TradePokemonRevealPhase_Setup(TradePokemonRevealPhase *tprPhase, int *unused)
{
    TradePokemonRevealPhase_InitGraphics(tprPhase);
    TradePokemonRevealPhase_Init3DScene(tprPhase);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 8, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    return 1;
}

int TradePokemonRevealPhase_Animate(TradePokemonRevealPhase *tprPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        if (IsScreenFadeDone()) {
            tprPhase->timer = 0;
            ModelSlideState_Start(tprPhase, &(tprPhase->task0));
            (*subStepCounter)++;
        }
        break;
    case 1:
        if (++(tprPhase->timer) > 8) {
            BgSlideState_Start(tprPhase, &(tprPhase->task1));
            (*subStepCounter)++;
        }
        break;
    case 2:
        if ((tprPhase->task1 == NULL) && (tprPhase->task0 == NULL)) {
            (*subStepCounter)++;
        }
        break;
    case 3:
        tprPhase->shimmerEffect = PaletteShimmerEffect_New(&(tprPhase->shimmerActive), -1);
        tprPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 4:
        if (++(tprPhase->timer) > 30) {
            ModelFadeState_Start(tprPhase->model, 31, 0, 40, &(tprPhase->task2));
            (*subStepCounter)++;
        }
        break;
    case 5:
        if (tprPhase->task2 == NULL) {
            PaletteShimmerEffect_Stop(tprPhase->shimmerEffect);
            (*subStepCounter)++;
        }
        break;
    case 6:
        if (tprPhase->shimmerActive == 0) {
            return 1;
        }
        break;
    }

    return 0;
}

int TradePokemonRevealPhase_Exit(TradePokemonRevealPhase *tprPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        tprPhase->bgScaleAnim = BgScaleAnimation_New(tprPhase->bgConfig, 0x1000, BG_SCALE_END, BG_SCALE_RATE, BG_SCALE_ACCELERATION, 1, &(tprPhase->bgScaleAnimDone));
        tprPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 1:
        if (++(tprPhase->timer) > 13) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone() && (tprPhase->bgScaleAnimDone)) {
            return 1;
        }
        break;
    }

    return 0;
}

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
