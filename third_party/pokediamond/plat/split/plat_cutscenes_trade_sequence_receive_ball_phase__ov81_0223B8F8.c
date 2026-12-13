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
#include "network_icon.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_0202419C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define CAMERA_ANGLE_X_ARRIVE 0x18E3
#define CAMERA_ANGLE_X_EXIT   0x1150

#define BALL_TARGET_ORBIT_RADIUS_X  75776
#define BALL_TARGET_ORBIT_RADIUS_Y  101376
#define BALL_INITIAL_ORBIT_RADIUS_X 2048
#define BALL_INITIAL_ORBIT_RADIUS_Y 2048
#define BALL_INITIAL_SCALE          512
#define BALL_TRANSITION_DURATION    12
#define BALL_INITIAL_ROTATION_ANGLE 55408
#define BALL_ROTATION_SPEED         62800
#define BALL_TARGET_ORBIT_CENTER_Y  (int)0xFFF3CE00
#define BALL_TARGET_ORBIT_CENTER_Z  823296
#define BALL_INITIAL_ORBIT_CENTER_Y 4025344
#define BALL_INITIAL_ORBIT_CENTER_Z 0xFFE44000
#define BALL_ENTRY_DURATION         70
#define BALL_INITIAL_ROTATION_X     8192

typedef struct BallArrivalPathState {
    void *arrivalPhase;
    SysTask *task;
    Trade3DScene *scene;
    Trade3DModel *model;
    VecFx32 orbitCenter;
    VecFx32 orbitOffset;
    VecFx32 modelPos;
    VecFx16 rotation;
    fx32 orbitCenterStepY;
    fx32 orbitCenterStepZ;
    fx32 orbitRadiusX;
    fx32 orbitRadiusY;
    fx32 orbitRadiusXStep;
    fx32 orbitRadiusYStep;
    fx32 targetOrbitRadiusX;
    fx32 targetOrbitRadiusY;
    fx32 scale;
    fx32 scaleStep;
    fx32 targetScale;
    int transitionFrames;
    int subState;
    int exitTimer;
    int frameCount;
    fx16 rotationAngle;
    fx16 rotationSpeed;
} BallArrivalPathState;

typedef struct TradeBallArrivalPhase {
    TradeSequenceData *sequenceData;
    int subStepCounter;
    int unused_08;
    BOOL screenSwapPending;
    SpriteAnimResources animResources;
    Sprite *sprite;
    BgConfig *bgConfig;
    Trade3DScene *scene;
    Trade3DModel *model;
    SysTask *task;
    BallArrivalPathState bapState;
} TradeBallArrivalPhase;

int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused);
int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state);
void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_FreeGraphics(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_Init3DScene(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_Free3DScene(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_CreateSprite(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_DeleteSprite(TradeBallArrivalPhase *arrivalPhase);
void BallArrivalPathState_Init(BallArrivalPathState *bapState);
void BallArrivalPathState_Stop(BallArrivalPathState *bapState);
void BallArrivalPathState_Start(TradeBallArrivalPhase *arrivalPhase, BallArrivalPathState *bapState);
BOOL BallArrivalPathState_IsDone(BallArrivalPathState *bapState);
void BallArrivalPathState_BeginTransition(BallArrivalPathState *bapState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration);
void BallArrivalPathState_Tick(BallArrivalPathState *bapState);
void BallArrivalPathState_Task(SysTask *task, void *param);
void ReceiveBall_ScreenSwapPending(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_VBlankCallback(void *param);

extern BOOL sOrbitEnabled;

void *ReceiveBall_New(TradeSequenceData *sequenceData);

void ReceiveBall_Free(void *param);

BOOL ReceiveBall_Run(void *param, int *state);

int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused);

int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state);

void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_FreeGraphics(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_Init3DScene(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_Free3DScene(TradeBallArrivalPhase *arrivalPhase)
{
    if (arrivalPhase->scene) {
        Trade3DScene_Free(arrivalPhase->scene);
    }
}

void ReceiveBall_CreateSprite(TradeBallArrivalPhase *arrivalPhase)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dImageProxy imgProxy;
    SpriteResourcesHeader srHeader;

    SpriteAnimResources_Load(&arrivalPhase->animResources, 93, 7, 8);

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    NNS_G2dInitImageProxy(&imgProxy);

    Graphics_LoadImageMapping(93, 9, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &imgProxy);
    Graphics_LoadPartialPalette(93, 10, NNS_G2D_VRAM_TYPE_2DMAIN, 0, 58, &plttProxy);

    SpriteResourcesHeader_InitFromAnimResources(&srHeader, &arrivalPhase->animResources, &imgProxy, &plttProxy, 1);
    arrivalPhase->sprite = TradeSequence_AddSprite(arrivalPhase->sequenceData, &srHeader, 128, 96, 0, NNS_G2D_VRAM_TYPE_2DMAIN);
    Sprite_SetDrawFlag(arrivalPhase->sprite, FALSE);
}

void ReceiveBall_DeleteSprite(TradeBallArrivalPhase *arrivalPhase)
{
    if (arrivalPhase->sprite) {
        Sprite_Delete(arrivalPhase->sprite);
    }

    SpriteAnimResources_Free(&arrivalPhase->animResources);
}

void BallArrivalPathState_Init(BallArrivalPathState *bapState)
{
    bapState->task = NULL;
}

void BallArrivalPathState_Stop(BallArrivalPathState *bapState)
{
    if (bapState->task) {
        SysTask_Done(bapState->task);
        bapState->task = NULL;
    }
}

void BallArrivalPathState_Start(TradeBallArrivalPhase *arrivalPhase, BallArrivalPathState *bapState)
{
    bapState->arrivalPhase = arrivalPhase;
    bapState->model = arrivalPhase->model;
    bapState->scene = arrivalPhase->scene;

    bapState->orbitCenter.x = 0;
    bapState->orbitCenter.y = BALL_INITIAL_ORBIT_CENTER_Y;
    bapState->orbitCenter.z = BALL_INITIAL_ORBIT_CENTER_Z;
    bapState->rotationAngle = BALL_INITIAL_ROTATION_ANGLE;
    bapState->rotationSpeed = BALL_ROTATION_SPEED;

    bapState->orbitCenterStepY = (BALL_TARGET_ORBIT_CENTER_Y - BALL_INITIAL_ORBIT_CENTER_Y) / BALL_ENTRY_DURATION;
    bapState->orbitCenterStepZ = (BALL_TARGET_ORBIT_CENTER_Z - BALL_INITIAL_ORBIT_CENTER_Z) / BALL_ENTRY_DURATION;

    bapState->subState = 0;
    bapState->exitTimer = 0;
    bapState->frameCount = 0;

    bapState->rotation.x = BALL_INITIAL_ROTATION_X;
    bapState->rotation.y = 0xe000;
    bapState->rotation.z = 0;

    Trade3DModel_SetRotation(bapState->model, &bapState->rotation);

    bapState->scale = BALL_INITIAL_SCALE;
    bapState->orbitRadiusX = BALL_INITIAL_ORBIT_RADIUS_X;
    bapState->orbitRadiusY = BALL_INITIAL_ORBIT_RADIUS_Y;
    bapState->transitionFrames = 0;

    BallArrivalPathState_BeginTransition(bapState, BALL_TARGET_ORBIT_RADIUS_X, BALL_TARGET_ORBIT_RADIUS_Y, FX32_ONE, BALL_TRANSITION_DURATION);
    BallArrivalPathState_Tick(bapState);
    Trade3DModel_SetPosition(bapState->model, &(bapState->modelPos));
    Trade3DModel_GetRotation(bapState->model, &(bapState->rotation));

    bapState->task = SysTask_Start(BallArrivalPathState_Task, bapState, 0);
}

BOOL BallArrivalPathState_IsDone(BallArrivalPathState *bapState)
{
    return bapState->task == NULL;
}

void BallArrivalPathState_BeginTransition(BallArrivalPathState *bapState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration)
{
    if (duration) {
        bapState->orbitRadiusXStep = (targetRadiusX - bapState->orbitRadiusX) / duration;
        bapState->orbitRadiusYStep = (targetRadiusY - bapState->orbitRadiusY) / duration;
        bapState->scaleStep = (targetScale - bapState->scale) / duration;
        bapState->targetOrbitRadiusX = targetRadiusX;
        bapState->targetOrbitRadiusY = targetRadiusY;
        bapState->targetScale = targetScale;
        bapState->transitionFrames = duration;
    }
}

void BallArrivalPathState_Tick(BallArrivalPathState *bapState);

void BallArrivalPathState_Task(SysTask *task, void *param);

void ReceiveBall_ScreenSwapPending(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_VBlankCallback(void *param);
