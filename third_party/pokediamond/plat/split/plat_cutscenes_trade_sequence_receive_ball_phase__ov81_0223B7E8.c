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

static int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused);
static int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state);
static void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_FreeGraphics(TradeBallArrivalPhase *arrivalPhase);
void ReceiveBall_Init3DScene(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_Free3DScene(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_CreateSprite(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_DeleteSprite(TradeBallArrivalPhase *arrivalPhase);
static void BallArrivalPathState_Init(BallArrivalPathState *bapState);
static void BallArrivalPathState_Stop(BallArrivalPathState *bapState);
static void BallArrivalPathState_Start(TradeBallArrivalPhase *arrivalPhase, BallArrivalPathState *bapState);
static BOOL BallArrivalPathState_IsDone(BallArrivalPathState *bapState);
static void BallArrivalPathState_BeginTransition(BallArrivalPathState *bapState, fx32 targetRadiusX, fx32 targetRadiusY, fx32 targetScale, int duration);
static void BallArrivalPathState_Tick(BallArrivalPathState *bapState);
static void BallArrivalPathState_Task(SysTask *task, void *param);
static void ReceiveBall_ScreenSwapPending(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_VBlankCallback(void *param);

extern BOOL sOrbitEnabled;

void *ReceiveBall_New(TradeSequenceData *sequenceData);

void ReceiveBall_Free(void *param);

BOOL ReceiveBall_Run(void *param, int *state);

int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused);

int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state);

void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_FreeGraphics(TradeBallArrivalPhase *arrivalPhase);

void ReceiveBall_Init3DScene(TradeBallArrivalPhase *arrivalPhase)
{
    static const GXRgb sEdgeColors[8] = {
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
        GX_RGB(4, 4, 4),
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

    arrivalPhase->scene = Trade3DScene_New(1, 0, 0, 0);
    arrivalPhase->model = Trade3DModel_Load(arrivalPhase->scene, 0, NARC_INDEX_GRAPHIC__DEMO_TRADE, 27, 0, 0, 0, 0);

    CameraAngle cameraAngle;

    cameraAngle.x = CAMERA_ANGLE_X_ARRIVE;
    cameraAngle.y = 0;
    cameraAngle.z = 0;

    Trade3DScene_SetCameraAngle(arrivalPhase->scene, &cameraAngle);
    cameraAngle.x = CAMERA_ANGLE_X_EXIT;

    Trade3DScene_AdjustCameraAngle(arrivalPhase->scene, &cameraAngle);
    Trade3DScene_SetFOV(arrivalPhase->scene, ((22 * 0xffff) / 360) / 2);

    VecFx32 vecFx;
    Trade3DScene_GetCameraPosition(arrivalPhase->scene, &vecFx);
}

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
