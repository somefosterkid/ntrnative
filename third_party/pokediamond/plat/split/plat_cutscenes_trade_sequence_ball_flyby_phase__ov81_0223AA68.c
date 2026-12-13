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

static void TradeBallFlybyPhase_Tick(TradeBallFlybyPhase *tbfPhase);
static int TradeBallFlybyPhase_Setup(TradeBallFlybyPhase *tbfPhase, int *unused);
static int TradeBallFlybyPhase_Animate(TradeBallFlybyPhase *tbfPhase, int *subStateCounter);
void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_FreeGraphics(TradeBallFlybyPhase *tbfPhase);
static void TradeBallFlybyPhase_Init3DScene(TradeBallFlybyPhase *tbfPhase);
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

void TradeBallFlybyPhase_InitGraphics(TradeBallFlybyPhase *tbfPhase)
{
    static const GXBanks banks = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_23_G,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_32_H,
        GX_VRAM_OBJ_16_F,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_0123_E
    };
    static const GraphicsModes modes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 1,
        .mosaic = FALSE,
    };
    u32 tilemapMember, tilesMember, paletteMember, paletteOffset;

    GXLayers_SetBanks(&banks);

    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);

    SetAllGraphicsModes(&modes);
    Bg_InitFromTemplate(tbfPhase->bgConfig, BG_LAYER_MAIN_3, &bgTemplate, 0);
    Bg_InitFromTemplate(tbfPhase->bgConfig, BG_LAYER_SUB_3, &bgTemplate, 0);

    switch (TradeSequence_GetBackground(tbfPhase->sequenceData)) {
    case 0:
    default:
        tilemapMember = 15;
        tilesMember = 16;
        paletteMember = 17;
        paletteOffset = 0;
        break;
    case 1:
        tilemapMember = 15;
        tilesMember = 16;
        paletteMember = 17;
        paletteOffset = 32;
        break;
    case 2:
        tilemapMember = 15;
        tilesMember = 16;
        paletteMember = 17;
        paletteOffset = 64;
        break;
    case 3:
        tilemapMember = 24;
        tilesMember = 25;
        paletteMember = 26;
        paletteOffset = 0;
        break;
    }

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilesMember, tbfPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilesMember, tbfPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilemapMember, tbfPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilemapMember, tbfPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Graphics_LoadPaletteWithSrcOffset(93, paletteMember, 0, paletteOffset, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, paletteMember, 4, paletteOffset, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Bg_SetOffset(tbfPhase->bgConfig, BG_LAYER_MAIN_3, 3, 256);
    Bg_SetOffset(tbfPhase->bgConfig, BG_LAYER_SUB_3, 3, 0);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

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
