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
#include "system.h"
#include "unk_0202419C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define CAMERA_ANGLE_X_ARRIVE 6371
#define CAMERA_ANGLE_X_EXIT   4432

#define BALL_TARGET_ORBIT_RADIUS_X  75776
#define BALL_TARGET_ORBIT_RADIUS_Y  101376
#define BALL_INITIAL_ROTATION_ANGLE 55408
#define BALL_ROTATION_SPEED         62800
#define BALL_INITIAL_CENTER_Y       0xFFF50E00
#define BALL_INITIAL_CENTER_Z       925696
#define BALL_TARGET_CENTER_Y        4025344
#define BALL_TARGET_CENTER_Z        (int)0xFFE44000
#define BALL_FLYBY_DURATION         60
#define BALL_INITIAL_ROTATION_X     8192

#define BALL_EXIT_ORBIT_RADIUS_X      2048
#define BALL_EXIT_ORBIT_RADIUS_Y      2048
#define BALL_EXIT_SCALE               512
#define BALL_EXIT_TRANSITION_DURATION 12

#define SPRITE_X 128
#define SPRITE_Y 96

typedef struct BallOrbitState {
    void *phase;
    SysTask *taskHandle;
    Trade3DScene *scene;
    Trade3DModel *model;
    VecFx32 center;
    VecFx32 orbitOffset;
    VecFx32 currentPos;
    VecFx16 rotation;
    fx32 centerYStep;
    fx32 centerZStep;
    fx32 orbitRadiusX;
    fx32 orbitRadiusY;
    fx32 orbitRadiusXStep;
    fx32 orbitRadiusYStep;
    fx32 scale;
    fx32 scaleStep;
    int transitionFrames;
    int state;
    int timer;
    int frameCount;
    fx16 angle;
    fx16 angleSpeed;
} BallOrbitState;

typedef struct TradeBallFlybyPhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int timer;
    BOOL screenSwapPending;
    SpriteAnimResources animResources;
    Sprite *sprite;
    BgConfig *bgConfig;
    Trade3DScene *scene;
    Trade3DModel *model;
    SysTask *unused_30;
    BallOrbitState ballOrbit;
} TradeBallFlybyPhase;

void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase);
int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused);
int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter);
void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_FreeGraphics(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_Init3DScene(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_Free3DScene(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_CreateSprite(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_DeleteSprite(TradeBallFlybyPhase *tbfPhase);
void BallOrbitState_Init(BallOrbitState *boState);
void BallOrbitState_Stop(BallOrbitState *boState);
void BallOrbitState_Start(TradeBallFlybyPhase *tbfPhase, BallOrbitState *boState);
BOOL BallOrbitState_IsDone(BallOrbitState *boState);
void BallOrbitState_SetOrbitRadius(BallOrbitState *boState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration);
void BallOrbitState_Tick(BallOrbitState *boState);
void BallOrbitState_Task(SysTask *task, void *param);
void TradeBallFlybyPhase_OnBallExited(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_ScreenSwapTask(SysTask *task, void *param);

void *TradeBallFlybyPhase_New(TradeSequenceData *sequenceData);

void TradeBallFlybyPhase_Free(void *param);

BOOL TradeBallFlybyPhase_Run(void *param, int *state);

void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase);

int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused);

int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter);

void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_FreeGraphics(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_Init3DScene(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_Free3DScene(TradeBallFlybyPhase *tbfPhase)
{
    if (tbfPhase->scene) {
        Trade3DScene_Free(tbfPhase->scene);
    }
}

void TradeBallFlybyPhase_CreateSprite(TradeBallFlybyPhase *tbfPhase)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dImageProxy imgProxy;
    SpriteResourcesHeader header;

    SpriteAnimResources_Load(&tbfPhase->animResources, 93, 7, 8);

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    NNS_G2dInitImageProxy(&imgProxy);

    Graphics_LoadImageMapping(93, 9, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &imgProxy);
    Graphics_LoadPartialPalette(93, 10, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &plttProxy);
    SpriteResourcesHeader_InitFromAnimResources(&header, &tbfPhase->animResources, &imgProxy, &plttProxy, 0);

    tbfPhase->sprite = TradeSequence_AddSprite(tbfPhase->sequenceData, &header, SPRITE_X, SPRITE_Y, 0, NNS_G2D_VRAM_TYPE_2DMAIN);

    Sprite_SetDrawFlag(tbfPhase->sprite, FALSE);
}

void TradeBallFlybyPhase_DeleteSprite(TradeBallFlybyPhase *tbfPhase)
{
    if (tbfPhase->sprite) {
        Sprite_Delete(tbfPhase->sprite);
    }

    SpriteAnimResources_Free(&tbfPhase->animResources);
}

void BallOrbitState_Init(BallOrbitState *boState)
{
    boState->taskHandle = NULL;
}

void BallOrbitState_Stop(BallOrbitState *boState)
{
    if (boState->taskHandle) {
        SysTask_Done(boState->taskHandle);
        boState->taskHandle = NULL;
    }
}

void BallOrbitState_Start(TradeBallFlybyPhase *tbfPhase, BallOrbitState *boState)
{
    boState->phase = tbfPhase;
    boState->model = tbfPhase->model;
    boState->scene = tbfPhase->scene;

    boState->center.x = 0;
    boState->center.y = BALL_INITIAL_CENTER_Y;
    boState->center.z = BALL_INITIAL_CENTER_Z;
    boState->angle = BALL_INITIAL_ROTATION_ANGLE;
    boState->angleSpeed = BALL_ROTATION_SPEED;

    boState->centerYStep = (BALL_TARGET_CENTER_Y - BALL_INITIAL_CENTER_Y) / BALL_FLYBY_DURATION;
    boState->centerZStep = (BALL_TARGET_CENTER_Z - BALL_INITIAL_CENTER_Z) / BALL_FLYBY_DURATION;

    boState->state = 0;
    boState->timer = 0;
    boState->frameCount = 0;

    boState->rotation.x = BALL_INITIAL_ROTATION_X;
    boState->rotation.y = 0xe000;
    boState->rotation.z = 0;

    Trade3DModel_SetRotation(boState->model, &boState->rotation);

    boState->scale = FX32_ONE;
    boState->orbitRadiusX = BALL_TARGET_ORBIT_RADIUS_X;
    boState->orbitRadiusY = BALL_TARGET_ORBIT_RADIUS_Y;
    boState->transitionFrames = 0;

    BallOrbitState_Tick(boState);
    Trade3DModel_SetPosition(boState->model, &(boState->currentPos));
    Trade3DModel_GetRotation(boState->model, &(boState->rotation));

    boState->taskHandle = SysTask_Start(BallOrbitState_Task, boState, 0);
}

BOOL BallOrbitState_IsDone(BallOrbitState *boState)
{
    return boState->taskHandle == NULL;
}

void BallOrbitState_SetOrbitRadius(BallOrbitState *boState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration)
{
    if (duration) {
        boState->orbitRadiusXStep = (targetRadiusX - boState->orbitRadiusX) / duration;
        boState->orbitRadiusYStep = (targetRadiusY - boState->orbitRadiusY) / duration;
        boState->scaleStep = (targetScale - boState->scale) / duration;
        boState->transitionFrames = duration;
    }
}

void BallOrbitState_Tick(BallOrbitState *boState);

void BallOrbitState_Task(SysTask *task, void *param);

void TradeBallFlybyPhase_OnBallExited(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_ScreenSwapTask(SysTask *task, void *param);
