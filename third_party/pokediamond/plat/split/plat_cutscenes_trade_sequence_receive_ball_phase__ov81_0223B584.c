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

int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused)
{
    ReceiveBall_InitGraphics(arrivalPhase);
    ReceiveBall_Init3DScene(arrivalPhase);
    ReceiveBall_CreateSprite(arrivalPhase);

    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 8, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    return 1;
}

int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state)
{
    switch (*state) {
    case 0:
        if (IsScreenFadeDone()) {
            Sprite_SetAnim(arrivalPhase->sprite, 3);
            Sprite_SetDrawFlag(arrivalPhase->sprite, TRUE);
            (*state)++;
        }
        break;
    case 1:
        if (Sprite_IsAnimated(arrivalPhase->sprite) == 0) {
            Sound_PlayEffect(SEQ_SE_DP_KOUKAN05_sseq);
            BallArrivalPathState_Start(arrivalPhase, &(arrivalPhase->bapState));
            Trade3DModel_SetEnabled(arrivalPhase->model, 1);
            (*state)++;
        }
        break;
    case 2:
        if (BallArrivalPathState_IsDone(&(arrivalPhase->bapState))) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 16, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*state)++;
        }
        break;
    case 3:
        if (IsScreenFadeDone()) {
            return 1;
        }
        break;
    }

    return 0;
}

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
