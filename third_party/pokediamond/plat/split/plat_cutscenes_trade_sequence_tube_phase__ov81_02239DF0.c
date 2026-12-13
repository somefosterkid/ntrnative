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

void TradeTubePhase_Free3DScene(TradeTubePhase *ttPhase)
{
    if (ttPhase->scene) {
        Trade3DScene_Free(ttPhase->scene);
    }
}

void TradeTubePhase_CreateSprites(TradeTubePhase *ttPhase)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dImageProxy imgProxy;
    SpriteResourcesHeader header;
    fx32 x, y;

    SpriteAnimResources_Load(&ttPhase->animResources, 93, 11, 12);

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    NNS_G2dInitImageProxy(&imgProxy);

    Graphics_LoadImageMapping(93, 13, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &imgProxy);
    Graphics_LoadImageMapping(93, 13, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DSUB, 0, 58, &imgProxy);
    Graphics_LoadPartialPalette(93, 14, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &plttProxy);
    Graphics_LoadPartialPalette(93, 14, NNS_G2D_VRAM_TYPE_2DSUB, 0, 58, &plttProxy);
    SpriteResourcesHeader_InitFromAnimResources(&header, &ttPhase->animResources, &imgProxy, &plttProxy, 1);
    MTRNG_SetSeed(SPRITE_RNG_SEED);

    for (int i = 0; i < 20; i++) {
        x = 12 + (MTRNG_Next() % 232);
        y = -28 + (MTRNG_Next() % 452);

        ttPhase->sprites[i][0] = TradeSequence_AddSprite(ttPhase->sequenceData, &header, x, y, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
        ttPhase->sprites[i][1] = TradeSequence_AddSprite(ttPhase->sequenceData, &header, x, y + 56, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

        Sprite_SetAnim(ttPhase->sprites[i][0], 0);
        Sprite_SetAnim(ttPhase->sprites[i][1], 1);
        Sprite_SetDrawFlag(ttPhase->sprites[i][0], FALSE);
        Sprite_SetDrawFlag(ttPhase->sprites[i][1], FALSE);
    }
}

void TradeTubePhase_DeleteSprites(TradeTubePhase *ttPhase)
{
    for (int i = 0; i < 20; i++) {
        if (ttPhase->sprites[i][0]) {
            Sprite_Delete(ttPhase->sprites[i][0]);
        }

        if (ttPhase->sprites[i][1]) {
            Sprite_Delete(ttPhase->sprites[i][1]);
        }
    }

    SpriteAnimResources_Free(&ttPhase->animResources);
}

void TradeTubePhase_RequestScreenSwap(TradeTubePhase *ttPhase)
{
    ttPhase->screenSwapPending = 1;
}

void TradeTubePhase_ScreenSwapTask(SysTask *task, void *param)
{
    TradeTubePhase *ttPhase = param;

    if (ttPhase->screenSwapPending) {
        ttPhase->screenSwapPending = 0;

        Bg_SetOffset(ttPhase->bgConfig, BG_LAYER_MAIN_2, 3, -256);
        Bg_SetOffset(ttPhase->bgConfig, BG_LAYER_SUB_2, 3, 0);
        Bg_ToggleLayer(BG_LAYER_MAIN_3, 0);
        Bg_ToggleLayer(BG_LAYER_SUB_3, 1);
        GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
        SysTask_Done(task);
    }
}

void TubeParticleScrollState_Start(TradeTubePhase *ttPhase, SysTask **task, TubeParticleScrollState *tpsState)
{
    tpsState->phase = ttPhase;
    tpsState->taskHandle = task;
    tpsState->activateTimer = 0;
    tpsState->nextSpriteToActivate = 0;

    for (int i = 0; i < 20; i++) {
        tpsState->spriteActive[i] = 0;
        tpsState->spritePos[i] = *(Sprite_GetPosition(ttPhase->sprites[i][0]));
    }

    *(tpsState->taskHandle) = SysTask_Start(TubeParticleScrollState_Task, tpsState, 0);

    if (*(tpsState->taskHandle) == NULL) {
        Heap_Free(tpsState);
    }
}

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
