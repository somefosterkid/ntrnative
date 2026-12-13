#include "applications/poketch/stopwatch/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define BUTTON_WIDTH_TILES  5
#define BUTTON_HEIGHT_TILES 11

// Sprite Data Indices
#define HOURS_TENS_DIGIT      0
#define HOURS_ONES_DIGIT      1
#define MINUTES_TENS_DIGIT    2
#define MINUTES_ONES_DIGIT    3
#define SECONDS_TENS_DIGIT    4
#define SECONDS_ONES_DIGIT    5
#define SUBSECONDS_TENS_DIGIT 6
#define SUBSECONDS_ONES_DIGIT 7
#define BUTTON_SPRITES        8

// Index of tile group in poketch.narc/00021.NCGR.lz
enum ButtonTileGroup {
    BUTTON_UNPRESSED = 0,
    BUTTON_PRESSED,
    BUTTON_BLINKING_BRIGHT,
    BUTTON_BLINKING_NORMAL,
    BUTTON_BLINKING_DARK,
    BUTTON_EXPLODING_PRESSED,
    BUTTON_EXPLODING_UNPRESSED,
};

typedef struct ButtonBlinkManager {
    u16 frameCount;
    u8 blinkState;
    u8 buttonTileGroup;
} ButtonBlinkManager;

void SetupSprites(PoketchStopwatchGraphics *graphics, const TimerState *timerState);
static void UnloadSprites(PoketchStopwatchGraphics *graphics);
void UpdateTimerDigits(PoketchStopwatchGraphics *graphics);
BOOL LoadObjectTiles(PoketchStopwatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_UpdateTimer(SysTask *task, void *graphics);
static void Task_UpdateGraphics(SysTask *task, void *taskMan);
static void Task_HandleInactiveTimerGraphics(SysTask *task, void *taskMan);
static void Task_HandleTimerTransition(SysTask *task, void *taskMan);
static void Task_HandleActiveTimer(SysTask *task, void *taskMan);
static void Task_HandleBeginButtonBlinking(SysTask *task, void *taskMan);
static void Task_HandleSpeedUpButtonBlinking(SysTask *task, void *taskMan);
static void Task_BeginExplosion(SysTask *task, void *taskMan);
static void Task_PostResetBlinkingAnimation(SysTask *task, void *taskMan);
static void Task_FreeGraphics(SysTask *task, void *taskMan);

static BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);
static void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);
struct PoketchSystem *FieldSystem_GetPoketchSystem(void);

BOOL PoketchStopwatchGraphics_New(PoketchStopwatchGraphics **dest, const TimerState *timerState, BgConfig *bgConfig);

void PoketchStopwatchGraphics_Free(PoketchStopwatchGraphics *graphics);

void Task_UpdateTimer(SysTask *task, void *graphics);

void UpdateTimerDigits(PoketchStopwatchGraphics *graphics);

extern const PoketchTask sStopwatchTasks[4];

void PoketchStopwatchGraphics_StartTask(PoketchStopwatchGraphics *graphics, enum StopwatchGraphicsTask taskID);

BOOL PoketchStopwatchGraphics_TaskIsNotActive(PoketchStopwatchGraphics *graphics, enum StopwatchGraphicsTask taskID);

BOOL PoketchStopwatchGraphics_NoActiveTasks(PoketchStopwatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawAppScreen(SysTask *task, void *taskMan)
{
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    GXSDispCnt dispCnt;
    PoketchStopwatchGraphics *bgGraphics = PoketchTask_GetTaskData(taskMan);

    Bg_InitFromTemplate(bgGraphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, stopwatch_bg_tiles_NCGR_lz, bgGraphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, stopwatch_NSCR_lz, bgGraphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);
    Bg_CopyTilemapBufferToVRAM(bgGraphics->bgConfig, BG_LAYER_SUB_2);

    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);

    LoadObjectTiles(graphics);
    SetupSprites(graphics, timerState);

    bgGraphics->timerUpdateTask = SysTask_Start(Task_UpdateTimer, bgGraphics, 3);

    UpdateTimerDigits(graphics);

    if (timerState->isActive) {
        PoketchStopwatchGraphics_StartTask(graphics, STOPWATCH_GRAPHICS_UPDATE);
    }

    dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);

    EndTask(taskMan);
}

BOOL LoadObjectTiles(PoketchStopwatchGraphics *graphics);

void SetupSprites(PoketchStopwatchGraphics *graphics, const TimerState *timerState);

void Task_UpdateGraphics(SysTask *task, void *taskMan);

void Task_HandleInactiveTimerGraphics(SysTask *task, void *taskMan);

void Task_HandleTimerTransition(SysTask *task, void *taskMan);

void Task_HandleActiveTimer(SysTask *task, void *taskMan);

void Task_HandleBeginButtonBlinking(SysTask *task, void *taskMan);

void Task_HandleSpeedUpButtonBlinking(SysTask *task, void *taskMan);

void Task_BeginExplosion(SysTask *task, void *taskMan);

void Task_PostResetBlinkingAnimation(SysTask *task, void *taskMan);

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);

void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);

void Task_FreeGraphics(SysTask *task, void *taskMan);

void UnloadSprites(PoketchStopwatchGraphics *graphics);
