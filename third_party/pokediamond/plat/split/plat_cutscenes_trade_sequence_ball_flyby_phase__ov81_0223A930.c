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

void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase)
{
    if (tbfPhase->scene) {
        G3X_Reset();

        Trade3DScene_Render(tbfPhase->scene);
        G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    }
}

int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused)
{
    TradeBallFlybyPhase_InitGraphics(tbfPhase);
    TradeBallFlybyPhase_Init3DScene(tbfPhase);
    TradeBallFlybyPhase_CreateSprite(tbfPhase);

    tbfPhase->screenSwapPending = 0;

    SysTask_ExecuteAfterVBlank(TradeBallFlybyPhase_ScreenSwapTask, tbfPhase, 0);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 3, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    return 1;
}

int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter)
{
    switch (*subStateCounter) {
    case 0:
        tbfPhase->timer = 0;
        (*subStateCounter)++;
        break;
    case 1:
        if (++(tbfPhase->timer) > 10) {
            Sound_PlayEffect(SEQ_SE_DP_KOUKAN06_sseq);
            BallOrbitState_Start(tbfPhase, &(tbfPhase->ballOrbit));
            Trade3DModel_SetEnabled(tbfPhase->model, 1);
            (*subStateCounter)++;
        }
        break;
    case 2:
        if (BallOrbitState_IsDone(&(tbfPhase->ballOrbit))) {
            Sound_PlayEffect(SEQ_SE_DP_KOUKAN07_sseq);
            Sprite_SetAnim(tbfPhase->sprite, 3);
            Sprite_SetDrawFlag(tbfPhase->sprite, TRUE);
            (*subStateCounter)++;
        }
        break;
    case 3:
        if (Sprite_IsAnimated(tbfPhase->sprite) == 0) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 16, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
            (*subStateCounter)++;
        }
        break;
    case 4:
        if (IsScreenFadeDone()) {
            return 1;
        }
    }

    return 0;
}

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
