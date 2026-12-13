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

static void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase);
static int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused);
static int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter);
static void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_FreeGraphics(TradeBallFlybyPhase *tbfPhase);
void TradeBallFlybyPhase_Init3DScene(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_Free3DScene(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_CreateSprite(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_DeleteSprite(TradeBallFlybyPhase *tbfPhase);
static void BallOrbitState_Init(BallOrbitState *boState);
static void BallOrbitState_Stop(BallOrbitState *boState);
static void BallOrbitState_Start(TradeBallFlybyPhase *tbfPhase, BallOrbitState *boState);
static BOOL BallOrbitState_IsDone(BallOrbitState *boState);
static void BallOrbitState_SetOrbitRadius(BallOrbitState *boState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration);
static void BallOrbitState_Tick(BallOrbitState *boState);
static void BallOrbitState_Task(SysTask *task, void *param);
static void TradeBallFlybyPhase_OnBallExited(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_ScreenSwapTask(SysTask *task, void *param);

void *TradeBallFlybyPhase_New(TradeSequenceData *sequenceData);

void TradeBallFlybyPhase_Free(void *param);

BOOL TradeBallFlybyPhase_Run(void *param, int *state);

void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase);

int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused);

int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter);

void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_FreeGraphics(TradeBallFlybyPhase *tbfPhase);

void TradeBallFlybyPhase_Init3DScene(TradeBallFlybyPhase *tbfPhase)
{
    static const GXRgb sEdgeColors[8] = {
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4)
    };
    NNS_G3dInit();

    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);

    G3X_EdgeMarking(1);
    G3X_SetEdgeColorTable(sEdgeColors);
    G3X_SetClearColor(GX_RGB(31, 31, 16), 0, 0x7fff, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    G3_ViewPort(0, 0, 255, 191);

    NNS_GfdInitFrmTexVramManager(1, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    G2_SetBG0Priority(0);

    tbfPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    tbfPhase->model = Trade3DModel_Load(tbfPhase->scene, 0, NARC_INDEX_GRAPHIC__DEMO_TRADE, 27, 0, 0, 0, 0);

    CameraAngle cameraAngle;

    cameraAngle.x = CAMERA_ANGLE_X_ARRIVE;
    cameraAngle.y = 0;
    cameraAngle.z = 0;

    Trade3DScene_SetCameraAngle(tbfPhase->scene, &cameraAngle);
    Trade3DScene_SetFOV(tbfPhase->scene, ((22 * 0xffff) / 360) / 2);

    VecFx32 vecFx;
    Trade3DScene_GetCameraPosition(tbfPhase->scene, &vecFx);
}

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
