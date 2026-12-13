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

void ReceiveBall_Free3DScene(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_CreateSprite(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_DeleteSprite(TradeBallArrivalPhase *arrivalPhase);

void BallArrivalPathState_Init(BallArrivalPathState *bapState);

void BallArrivalPathState_Stop(BallArrivalPathState *bapState);

void BallArrivalPathState_Start(TradeBallArrivalPhase *arrivalPhase, BallArrivalPathState *bapState);

BOOL BallArrivalPathState_IsDone(BallArrivalPathState *bapState);

void BallArrivalPathState_BeginTransition(BallArrivalPathState *bapState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration);

void BallArrivalPathState_Tick(BallArrivalPathState *bapState);

void BallArrivalPathState_Task(SysTask *task, void *param)
{
    BallArrivalPathState *bapState = param;

    if (bapState->frameCount < BALL_ENTRY_DURATION) {
        bapState->frameCount++;
    }

    switch (bapState->subState) {
    case 0:
        BallArrivalPathState_Tick(bapState);
        Trade3DModel_SetPosition(bapState->model, &(bapState->modelPos));

        if (++(bapState->frameCount) >= BALL_TRANSITION_DURATION) {
            bapState->frameCount = 0;
            bapState->subState++;
        }
        break;
    case 1:
        if (Trade3DModel_IsInView(bapState->model) == 0) {
            ReceiveBall_ScreenSwapPending(bapState->arrivalPhase);
            bapState->subState++;
        } else {
            bapState->orbitCenter.y += bapState->orbitCenterStepY;
            bapState->orbitCenter.z += bapState->orbitCenterStepZ;
            BallArrivalPathState_Tick(bapState);
            Trade3DModel_SetPosition(bapState->model, &(bapState->modelPos));
        }
        break;
    case 2:
        bapState->orbitCenter.y += bapState->orbitCenterStepY;
        bapState->orbitCenter.z += bapState->orbitCenterStepZ;

        BallArrivalPathState_Tick(bapState);
        Trade3DModel_SetPosition(bapState->model, &(bapState->modelPos));

        if (bapState->frameCount >= BALL_ENTRY_DURATION) {
            Trade3DModel_SetEnabled(bapState->model, 0);
            bapState->exitTimer = 0;
            bapState->subState++;
        }
        break;
    case 3:
        if (++(bapState->exitTimer) > 8) {
            bapState->task = NULL;
            SysTask_Done(task);
        }
        break;
    }
}

void ReceiveBall_ScreenSwapPending(TradeBallArrivalPhase *arrivalPhase)
{
    arrivalPhase->screenSwapPending = 1;
}

void ReceiveBall_VBlankCallback(void *param)
{
    TradeBallArrivalPhase *arrivalPhase = param;

    if (arrivalPhase->scene) {
        G3X_Reset();
        Trade3DScene_Render(arrivalPhase->scene);
        G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    }

    if (arrivalPhase->screenSwapPending) {
        CameraAngle cameraAngle;

        cameraAngle.x = -CAMERA_ANGLE_X_EXIT;
        cameraAngle.y = 0;
        cameraAngle.z = 0;

        Bg_SetOffset(arrivalPhase->bgConfig, BG_LAYER_MAIN_3, 3, 256);
        Bg_SetOffset(arrivalPhase->bgConfig, BG_LAYER_SUB_3, 3, 0);

        Trade3DScene_AdjustCameraAngle(arrivalPhase->scene, &cameraAngle);
        GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);

        arrivalPhase->screenSwapPending = 0;
    }
}
