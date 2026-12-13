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

void BallPathState_EntryTask(SysTask *task, void *param)
{
    BallPathState *bpState = param;

    if (bpState->entryFramesRemaining) {
        bpState->currentY += bpState->yStep;
        bpState->currentPos.y = bpState->currentY;

        if (--(bpState->entryFramesRemaining) <= 0) {
            bpState->yAccel = BALL_EXIT_Y_ACCEL;
            bpState->yStep = 0;

            BallPathState_SetOrbitRadius(bpState, 0x4000, 0x4000, 60);
            BallPathState_SetAxisRotStep(bpState, 0, -0x800, 30);
            bpState->midpointReached = 1;
            SysTask_SetCallback(task, BallPathState_ExitTask);
        }
    }

    BallPathState_Tick(bpState);
    Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
    Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));
}

void BallPathState_ExitTask(SysTask *unused, void *param)
{
    BallPathState *bpState = param;

    if (bpState->exitedView == 0) {
        bpState->yStep += bpState->yAccel;
        bpState->currentY += bpState->yStep;
        bpState->currentPos.y = bpState->currentY;

        BallPathState_Tick(bpState);
        Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
        Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));

        if (Trade3DModel_IsInView(bpState->model) == 0) {
            Trade3DModel_SetEnabled(bpState->model, 0);
            bpState->exitedView = 1;
        }
    }
}

BOOL BallPathState_IsDone(SysTask *task)
{
    BallPathState *bpState = SysTask_GetParam(task);
    return bpState->exitedView;
}

BOOL BallPathState_IsAtMidpoint(SysTask *task)
{
    BallPathState *bpState = SysTask_GetParam(task);
    return bpState->midpointReached;
}

void BallPathState_StartReturn(SysTask *task)
{
    BallPathState *bpState = SysTask_GetParam(task);
    CameraAngle cameraAngle;

    bpState->exitedView = 0;
    cameraAngle.x = cameraAngle.y = cameraAngle.z = 0;

    Trade3DScene_ComputeProjection(bpState->scene, 1);
    Trade3DScene_SetCameraAngle(bpState->scene, &cameraAngle);

    bpState->yStep = (BALL_RETURN_TARGET_Y - BALL_RETURN_START_Y) / BALL_RETURN_ENTRY_DURATION;
    bpState->currentY = BALL_RETURN_START_Y + bpState->yStep;
    bpState->entryFramesRemaining = BALL_RETURN_ENTRY_DURATION;
    bpState->currentPos.y = bpState->currentY;

    BallPathState_SetOrbitRadius(bpState, 0x0, 0x0, 20);
    BallPathState_SetAxisRotStep(bpState, 1, -(bpState->rotationSpeed), 30);
    BallPathState_SetAxisRotStep(bpState, 2, 0x100, 50);
    Trade3DModel_SetScale(bpState->model, BALL_RETURN_SCALE);
    Trade3DModel_SetEnabled(bpState->model, 1);

    SysTask_SetCallback(task, BallPathState_ReturnApproachTask);
}

void BallPathState_ReturnApproachTask(SysTask *task, void *param)
{
    BallPathState *bpState = param;

    BallPathState_Tick(bpState);

    if (bpState->entryFramesRemaining) {
        bpState->currentY += bpState->yStep;
        bpState->currentPos.y = bpState->currentY;

        if (--(bpState->entryFramesRemaining) == 0) {
            SysTask_SetCallback(task, BallPathState_ReturnCoastTask);
        }
    }

    Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
    Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));
}

void BallPathState_ReturnCoastTask(SysTask *task, void *param)
{
    BallPathState *bpState = param;

    BallPathState_Tick(bpState);

    if (++(bpState->entryFramesRemaining) > BALL_RETURN_COAST_DURATION) {
        bpState->yStep = (BALL_RETURN_FINAL_TARGET_Y - bpState->currentY) / BALL_RETURN_FINAL_APPROACH_DURATION;
        bpState->entryFramesRemaining = BALL_RETURN_FINAL_APPROACH_DURATION;
        SysTask_SetCallback(task, BallPathState_ReturnFinalApproachTask);
    }

    Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
    Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));
}

void BallPathState_ReturnFinalApproachTask(SysTask *task, void *param)
{
    BallPathState *bpState = param;

    BallPathState_Tick(bpState);

    if (bpState->entryFramesRemaining) {
        bpState->currentY += bpState->yStep;
        bpState->currentPos.y = bpState->currentY;

        if (--(bpState->entryFramesRemaining) == 0) {
            SysTask_SetCallback(task, BallPathState_ReturnCoast2Task);
        }
    }

    Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
    Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));
}

void BallPathState_ReturnCoast2Task(SysTask *task, void *param)
{
    BallPathState *bpState = param;

    BallPathState_Tick(bpState);

    if (++(bpState->entryFramesRemaining) > BALL_RETURN_COAST2_DURATION) {
        bpState->yStep = BALL_RETURN_EXIT_Y_STEP;
        SysTask_SetCallback(task, BallPathState_ReturnExitTask);
    }

    Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
    Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));
}

void BallPathState_ReturnExitTask(SysTask *unused, void *param)
{
    BallPathState *bpState = param;

    if (bpState->exitedView == 0) {
        BallPathState_Tick(bpState);

        bpState->currentY += bpState->yStep;
        bpState->currentPos.y = bpState->currentY;

        Trade3DModel_SetPosition(bpState->model, &(bpState->currentPos));
        Trade3DModel_SetRotation(bpState->model, &(bpState->rotation));

        if (Trade3DModel_IsInView(bpState->model) == 0) {
            bpState->exitedView = 1;
        }
    }
}
