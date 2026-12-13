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

static int ReceiveBall_Setup(TradeBallArrivalPhase *arrivalPhase, int *unused);
static int ReceiveBall_Animate(TradeBallArrivalPhase *arrivalPhase, int *state);
void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_FreeGraphics(TradeBallArrivalPhase *arrivalPhase);
static void ReceiveBall_Init3DScene(TradeBallArrivalPhase *arrivalPhase);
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

void ReceiveBall_InitGraphics(TradeBallArrivalPhase *arrivalPhase)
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
    static const BgTemplate template = {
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
    u32 tilemapIdx, tilesIdx, paletteIdx, paletteOffset;

    GXLayers_SetBanks(&banks);
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    SetAllGraphicsModes(&modes);

    Bg_InitFromTemplate(arrivalPhase->bgConfig, BG_LAYER_MAIN_3, &template, 0);
    Bg_InitFromTemplate(arrivalPhase->bgConfig, BG_LAYER_SUB_3, &template, 0);

    switch (TradeSequence_GetBackground(arrivalPhase->sequenceData)) {
    case TRADE_BACKGROUND_DAY:
    default:
        tilemapIdx = 15;
        tilesIdx = 16;
        paletteIdx = 17;
        paletteOffset = 0x0;
        break;
    case TRADE_BACKGROUND_EVENING:
        tilemapIdx = 15;
        tilesIdx = 16;
        paletteIdx = 17;
        paletteOffset = 0x20;
        break;
    case TRADE_BACKGROUND_NIGHT:
        tilemapIdx = 15;
        tilesIdx = 16;
        paletteIdx = 17;
        paletteOffset = 0x40;
        break;
    case TRADE_BACKGROUND_WIFI:
        tilemapIdx = 24;
        tilesIdx = 25;
        paletteIdx = 26;
        paletteOffset = 0x0;
        break;
    }

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilesIdx, arrivalPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilesIdx, arrivalPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilemapIdx, arrivalPhase->bgConfig, 3, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__DEMO_TRADE, tilemapIdx, arrivalPhase->bgConfig, 7, 0, 0, 1, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Graphics_LoadPaletteWithSrcOffset(93, paletteIdx, 0, paletteOffset, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);
    Graphics_LoadPaletteWithSrcOffset(93, paletteIdx, 4, paletteOffset, 0, 0x20, HEAP_ID_TRADE_SEQUENCE_PHASE);

    Bg_SetOffset(arrivalPhase->bgConfig, BG_LAYER_MAIN_3, 3, 0);
    Bg_SetOffset(arrivalPhase->bgConfig, BG_LAYER_SUB_3, 3, 256);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    NetworkIcon_Init();
    NetworkIcon_CreateOnSubScreen(1, HEAP_ID_TRADE_SEQUENCE);
}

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
