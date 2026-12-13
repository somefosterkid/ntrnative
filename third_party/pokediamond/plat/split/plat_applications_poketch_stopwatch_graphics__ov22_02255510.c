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

static void SetupSprites(PoketchStopwatchGraphics *graphics, const TimerState *timerState);
static void UnloadSprites(PoketchStopwatchGraphics *graphics);
static void UpdateTimerDigits(PoketchStopwatchGraphics *graphics);
static BOOL LoadObjectTiles(PoketchStopwatchGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawAppScreen(SysTask *task, void *taskMan);
static void Task_UpdateTimer(SysTask *task, void *graphics);
static void Task_UpdateGraphics(SysTask *task, void *taskMan);
static void Task_HandleInactiveTimerGraphics(SysTask *task, void *taskMan);
static void Task_HandleTimerTransition(SysTask *task, void *taskMan);
static void Task_HandleActiveTimer(SysTask *task, void *taskMan);
static void Task_HandleBeginButtonBlinking(SysTask *task, void *taskMan);
static void Task_HandleSpeedUpButtonBlinking(SysTask *task, void *taskMan);
static void Task_BeginExplosion(SysTask *task, void *taskMan);
static void Task_PostResetBlinkingAnimation(SysTask *task, void *taskMan);
static void Task_FreeGraphics(SysTask *task, void *taskMan);

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);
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

void Task_DrawAppScreen(SysTask *task, void *taskMan);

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

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState)
{
    static const u8 blinkingButtonTileGroups[] = {
        BUTTON_BLINKING_BRIGHT,
        BUTTON_BLINKING_NORMAL,
        BUTTON_BLINKING_DARK,
    };

    if (++blinkManager->frameCount > framesPerBlinkState) {
        blinkManager->frameCount = 0;

        if (++blinkManager->blinkState >= NELEMS(blinkingButtonTileGroups)) {
            blinkManager->blinkState = 0;
        }

        blinkManager->buttonTileGroup = blinkingButtonTileGroups[blinkManager->blinkState];
        return TRUE;
    }

    return FALSE;
}

void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);

void Task_FreeGraphics(SysTask *task, void *taskMan);

void UnloadSprites(PoketchStopwatchGraphics *graphics);
