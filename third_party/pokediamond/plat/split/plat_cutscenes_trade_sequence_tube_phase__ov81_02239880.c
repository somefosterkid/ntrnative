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

int TradeTubePhase_AnimateBall(TradeTubePhase *ttPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        ttPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 1:
        if (++(ttPhase->timer) > 8) {
            ModelFadeState_Start(ttPhase->model, 0, 31, 24);
            ttPhase->task0 = BallPathState_Start(ttPhase);
            Trade3DModel_SetAlpha(ttPhase->model, 0);
            Trade3DModel_SetEnabled(ttPhase->model, 1);
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (BallPathState_IsAtMidpoint(ttPhase->task0)) {
            (*subStepCounter)++;
        }
        break;
    case 3:
        if (BallPathState_IsDone(ttPhase->task0)) {
            (*subStepCounter)++;
        }
        break;
    case 4:
        TradeTubePhase_RequestScreenSwap(ttPhase);
        return 1;
    }

    return 0;
}

int TradeTubePhase_Exit(TradeTubePhase *ttPhase, int *subStepCounter)
{
    switch (*subStepCounter) {
    case 0:
        BallPathState_StartReturn(ttPhase->task0);
        ttPhase->timer = 0;
        (*subStepCounter)++;
        break;
    case 1:
        if (++(ttPhase->timer) > 2) {
            ttPhase->timer = 0;
            PaletteShimmerEffect_Stop(ttPhase->shimmerEffect);
            (*subStepCounter)++;
        }
        break;
    case 2:
        if (ttPhase->shimmerActive == 0) {
            TubeBgScrollState_Start(ttPhase, &(ttPhase->task1));
            (*subStepCounter)++;
        }
        break;
    case 3:
        if (ttPhase->timer < 40) {
            if (++(ttPhase->timer) == 40) {
                Sound_PlayEffect(SEQ_SE_DP_KOUKAN10_sseq);
            }
        }

        if (BallPathState_IsDone(ttPhase->task0)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 4, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*subStepCounter)++;
        }
        break;
    case 4:
        if (IsScreenFadeDone()) {
            return 1;
        }
    }

    return 0;
}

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
