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

void TradeTubePhase_Free3DScene(TradeTubePhase *ttPhase);
void TradeTubePhase_Tick(TradeTubePhase *ttPhase);
int TradeTubePhase_Setup(TradeTubePhase *ttPhase, int *unused);
int TradeTubePhase_WaitForAnimation(TradeTubePhase *ttPhase, int *subStepCounter);
int TradeTubePhase_AnimateBall(TradeTubePhase *ttPhase, int *subStepCounter);
int TradeTubePhase_Exit(TradeTubePhase *ttPhase, int *subStepCounter);
void TradeTubePhase_InitGraphics(TradeTubePhase *ttPhase);
void TradeTubePhase_FreeGraphics(TradeTubePhase *ttPhase);
void TradeTubePhase_Init3DScene(TradeTubePhase *ttPhase);
void TradeTubePhase_CreateSprites(TradeTubePhase *ttPhase);
void TradeTubePhase_DeleteSprites(TradeTubePhase *ttPhase);
void TradeTubePhase_RequestScreenSwap(TradeTubePhase *ttPhase);
void TradeTubePhase_ScreenSwapTask(SysTask *task, void *param);
void TubeParticleScrollState_Task(SysTask *task, void *param);
void TubeParticleScrollState_Stop(SysTask *task);
void TubeBgScrollState_Start(TradeTubePhase *ttPhase, SysTask **task);
void TubeBgScrollState_Task(SysTask *task, void *param);
void TubeBgScrollState_Stop(SysTask *task);
void ModelFadeState_Start(Trade3DModel *model, int currentValue, int targetValue, int framesRemaining);
void ModelFadeState_Task(SysTask *task, void *param);
SysTask *BallPathState_Start(TradeTubePhase *ttPhase);
void BallPathState_SetRotationSpeed(BallPathState *bpState, fx32 targetSpeed, int duration);
void BallPathState_SetOrbitRadius(BallPathState *bpState, fx32 targetRadiusX, fx32 targetRadiusZ, int duration);
void BallPathState_SetAxisRotStep(BallPathState *bpState, int axis, fx32 targetValue, int duration);
void BallPathState_Tick(BallPathState *bpState);
void BallPathState_EntryTask(SysTask *task, void *param);
void BallPathState_ExitTask(SysTask *task, void *param);
BOOL BallPathState_IsDone(SysTask *task);
BOOL BallPathState_IsAtMidpoint(SysTask *task);
void BallPathState_StartReturn(SysTask *task);
void BallPathState_ReturnApproachTask(SysTask *task, void *param);
void BallPathState_ReturnCoastTask(SysTask *task, void *param);
void BallPathState_ReturnFinalApproachTask(SysTask *task, void *param);
void BallPathState_ReturnCoast2Task(SysTask *task, void *param);
void BallPathState_ReturnExitTask(SysTask *task, void *param);

void *TradeTubePhase_New(TradeSequenceData *sequenceData);

void TradeTubePhase_Free(void *param);

BOOL TradeTubePhase_Run(void *param, int *state);

void TradeTubePhase_Tick(TradeTubePhase *ttPhase);

int TradeTubePhase_Setup(TradeTubePhase *ttPhase, int *unused);

int TradeTubePhase_WaitForAnimation(TradeTubePhase *ttPhase, int *subStepCounter);

int TradeTubePhase_AnimateBall(TradeTubePhase *ttPhase, int *subStepCounter);

int TradeTubePhase_Exit(TradeTubePhase *ttPhase, int *subStepCounter);

void TradeTubePhase_InitGraphics(TradeTubePhase *ttPhase);

void TradeTubePhase_FreeGraphics(TradeTubePhase *ttPhase);

void TradeTubePhase_Init3DScene(TradeTubePhase *ttPhase);

void TradeTubePhase_Free3DScene(TradeTubePhase *ttPhase);

void TradeTubePhase_CreateSprites(TradeTubePhase *ttPhase);

void TradeTubePhase_DeleteSprites(TradeTubePhase *ttPhase);

void TradeTubePhase_RequestScreenSwap(TradeTubePhase *ttPhase);

void TradeTubePhase_ScreenSwapTask(SysTask *task, void *param);

void TubeParticleScrollState_Start(TradeTubePhase *ttPhase, SysTask **task, TubeParticleScrollState *tpsState);

void TubeParticleScrollState_Task(SysTask *unused, void *param);

void TubeParticleScrollState_Stop(SysTask *task)
{
    if (task) {
        TubeParticleScrollState *tpsState = SysTask_GetParam(task);

        *(tpsState->taskHandle) = NULL;
        SysTask_Done(task);
    }
}

void TubeBgScrollState_Start(TradeTubePhase *ttPhase, SysTask **task)
{
    TubeBgScrollState *tbsState = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(TubeBgScrollState));

    if (tbsState) {
        tbsState->phase = ttPhase;
        tbsState->bgConfig = ttPhase->bgConfig;
        tbsState->mainBgStartOffset = Bg_GetYOffset(tbsState->bgConfig, 2) << 12;
        tbsState->subBgStartOffset = Bg_GetYOffset(tbsState->bgConfig, 6) << 12;
        tbsState->scrollAccel = 0;
        tbsState->totalScrolled = 0;
        tbsState->taskHandle = task;
        tbsState->particleTask = NULL;

        *task = SysTask_ExecuteOnVBlank(TubeBgScrollState_Task, tbsState, 0);

        if (*task == NULL) {
            Heap_Free(tbsState);
        }
    }
}

void TubeBgScrollState_Task(SysTask *unused, void *param)
{
    TubeBgScrollState *tbsState = param;

    if (tbsState->totalScrolled < BG_SCROLL_MAX) {
        tbsState->scrollAccel += BG_SCROLL_ACCEL;
        tbsState->totalScrolled += tbsState->scrollAccel;

        Bg_SetOffset(tbsState->bgConfig, BG_LAYER_MAIN_2, 3, (tbsState->mainBgStartOffset - tbsState->totalScrolled) >> 12);
        Bg_SetOffset(tbsState->bgConfig, BG_LAYER_SUB_2, 3, (tbsState->subBgStartOffset - tbsState->totalScrolled) >> 12);

        if (tbsState->totalScrolled >= (128 << 12)) {
            if (tbsState->particleTask == NULL) {
                TubeParticleScrollState_Start(tbsState->phase, &(tbsState->particleTask), &(tbsState->particleState));
            }
        }
    }
}

void TubeBgScrollState_Stop(SysTask *task)
{
    if (task) {
        TubeBgScrollState *tbsState = SysTask_GetParam(task);

        *(tbsState->taskHandle) = NULL;
        TubeParticleScrollState_Stop(tbsState->particleTask);
        Heap_Free(tbsState);
        SysTask_Done(task);
    }
}

void ModelFadeState_Start(Trade3DModel *model, int currentValue, int targetValue, int framesRemaining)
{
    ModelFadeState *mfState = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(ModelFadeState));

    if (mfState) {
        mfState->currentValue = currentValue << 12;
        mfState->targetValue = targetValue << 12;
        mfState->step = (mfState->targetValue - mfState->currentValue) / framesRemaining;
        mfState->framesRemaining = framesRemaining;
        mfState->model = model;

        Trade3DModel_SetAlpha(model, currentValue);
        SysTask_Start(ModelFadeState_Task, mfState, 0);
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
        Heap_Free(mfState);
        SysTask_Done(task);
    }
}

SysTask *BallPathState_Start(TradeTubePhase *ttPhase)
{
    BallPathState *bpState = &(ttPhase->ballAnim);

    Trade3DModel_GetPosition(ttPhase->model, &bpState->orbitCenter);
    Trade3DModel_GetRotation(ttPhase->model, &bpState->rotation);

    bpState->currentPos = bpState->orbitCenter;
    bpState->scene = ttPhase->scene;
    bpState->model = ttPhase->model;
    bpState->currentY = bpState->orbitCenter.y;
    bpState->yStep = (BALL_ENTRY_TARGET_Y - bpState->orbitCenter.y) / BALL_ENTRY_DURATION;
    bpState->entryFramesRemaining = BALL_ENTRY_DURATION;
    bpState->orbitRadiusX = 0;
    bpState->orbitRadiusZ = 0;
    bpState->orbitRadiusXStep = 0;
    bpState->orbitRadiusZStep = 0;
    bpState->angleAccum = 0;
    bpState->rotationSpeed = BALL_INITIAL_ROTATION_SPEED;
    bpState->rotationSpeedStep = 0;
    bpState->midpointReached = 0;

    for (int i = 0; i < 3; i++) {
        bpState->axisRotAnimators[i].currentValue = 0;
        bpState->axisRotAnimators[i].step = 0;
        bpState->axisRotAnimators[i].targetValue = 0;
        bpState->axisRotAnimators[i].framesRemaining = 0;
    }

    bpState->exitedView = 0;

    BallPathState_SetRotationSpeed(bpState, BALL_TARGET_ROTATION_SPEED, BALL_ENTRY_DURATION);
    BallPathState_SetOrbitRadius(bpState, BALL_ORBIT_RADIUS_X, BALL_ORBIT_RADIUS_Z, BALL_ENTRY_DURATION);

    return SysTask_Start(BallPathState_EntryTask, bpState, 0);
}

void BallPathState_SetRotationSpeed(BallPathState *bpState, fx32 targetSpeed, int duration)
{
    if (duration) {
        bpState->rotationSpeedStep = (int)(targetSpeed - bpState->rotationSpeed) / duration;
        bpState->rotationSpeed += bpState->rotationSpeedStep;
    } else {
        bpState->rotationSpeed = targetSpeed;
    }

    bpState->targetRotationSpeed = targetSpeed;
    bpState->rotSpeedTransitionFrames = duration;
}

void BallPathState_SetOrbitRadius(BallPathState *bpState, fx32 targetRadiusX, fx32 targetRadiusZ, int duration)
{
    if (duration) {
        bpState->orbitRadiusXStep = (targetRadiusX - bpState->orbitRadiusX) / duration;
        bpState->orbitRadiusZStep = (targetRadiusZ - bpState->orbitRadiusZ) / duration;
        bpState->orbitRadiusX += bpState->orbitRadiusXStep;
        bpState->orbitRadiusZ += bpState->orbitRadiusZStep;
        bpState->targetOrbitRadiusX = targetRadiusX;
        bpState->targetOrbitRadiusZ = targetRadiusZ;
    }

    bpState->orbitTransitionFrames = duration;
}

void BallPathState_SetAxisRotStep(BallPathState *bpState, int axis, fx32 targetValue, int duration)
{
    if (duration) {
        bpState->axisRotAnimators[axis].step = (targetValue - bpState->axisRotAnimators[axis].currentValue) / duration;
    }

    bpState->axisRotAnimators[axis].targetValue = targetValue;
    bpState->axisRotAnimators[axis].framesRemaining = duration;
}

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
