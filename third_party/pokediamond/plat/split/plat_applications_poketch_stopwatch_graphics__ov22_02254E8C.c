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
void UnloadSprites(PoketchStopwatchGraphics *graphics);
void UpdateTimerDigits(PoketchStopwatchGraphics *graphics);
BOOL LoadObjectTiles(PoketchStopwatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_UpdateTimer(SysTask *task, void *graphics);
void Task_UpdateGraphics(SysTask *task, void *taskMan);
void Task_HandleInactiveTimerGraphics(SysTask *task, void *taskMan);
void Task_HandleTimerTransition(SysTask *task, void *taskMan);
void Task_HandleActiveTimer(SysTask *task, void *taskMan);
void Task_HandleBeginButtonBlinking(SysTask *task, void *taskMan);
void Task_HandleSpeedUpButtonBlinking(SysTask *task, void *taskMan);
void Task_BeginExplosion(SysTask *task, void *taskMan);
void Task_PostResetBlinkingAnimation(SysTask *task, void *taskMan);
void Task_FreeGraphics(SysTask *task, void *taskMan);

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);
void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);
struct PoketchSystem *FieldSystem_GetPoketchSystem(void);

BOOL PoketchStopwatchGraphics_New(PoketchStopwatchGraphics **dest, const TimerState *timerState, BgConfig *bgConfig)
{
    PoketchStopwatchGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchStopwatchGraphics));

    if (graphics != NULL) {
        graphics->timerState = timerState;
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->bgConfig = BgConfig_New(HEAP_ID_POKETCH_APP);

        if (graphics->bgConfig == NULL) {
            return FALSE;
        }

        if (PoketchAnimation_LoadSpriteFromNARC(&graphics->voltorbSprites, NARC_INDEX_GRAPHIC__POKETCH, stopwatch_cell_NCER_lz, stopwatch_anim_NANR_lz, HEAP_ID_POKETCH_APP)) {
            if (PoketchAnimation_LoadSpriteFromNARC(&graphics->digitSprites, NARC_INDEX_GRAPHIC__POKETCH, digits_cell_NCER_lz, digits_anim_NANR_lz, HEAP_ID_POKETCH_APP)) {
                PoketchTask_InitActiveTaskList(graphics->activeTasks, STOPWATCH_TASK_SLOTS);
                graphics->timerUpdateTask = NULL;
                *dest = graphics;
                return TRUE;
            } else {
                PoketchAnimation_FreeSpriteData(&graphics->voltorbSprites);
            }
        }
    }

    return FALSE;
}

void PoketchStopwatchGraphics_Free(PoketchStopwatchGraphics *graphics)
{
    if (graphics) {
        if (graphics->bgConfig) {
            Heap_Free(graphics->bgConfig);
        }

        Heap_Free(graphics);
    }
}

void Task_UpdateTimer(SysTask *task, void *graphics)
{
    UpdateTimerDigits(graphics);
}

void UpdateTimerDigits(PoketchStopwatchGraphics *graphics)
{
    u32 tens_digit, ones_digit;

    CP_SetDiv32_32(graphics->timerState->hours, 10);

    tens_digit = CP_GetDivResult32();
    ones_digit = CP_GetDivRemainder32();

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[HOURS_TENS_DIGIT], tens_digit);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[HOURS_ONES_DIGIT], ones_digit);

    CP_SetDiv32_32(graphics->timerState->minutes, 10);

    tens_digit = CP_GetDivResult32();
    ones_digit = CP_GetDivRemainder32();

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[MINUTES_TENS_DIGIT], tens_digit);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[MINUTES_ONES_DIGIT], ones_digit);

    CP_SetDiv32_32(graphics->timerState->seconds, 10);

    tens_digit = CP_GetDivResult32();
    ones_digit = CP_GetDivRemainder32();

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[SECONDS_TENS_DIGIT], tens_digit);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[SECONDS_ONES_DIGIT], ones_digit);

    CP_SetDiv32_32(graphics->timerState->subseconds, 10);

    tens_digit = CP_GetDivResult32();
    ones_digit = CP_GetDivRemainder32();

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[SUBSECONDS_TENS_DIGIT], tens_digit);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[SUBSECONDS_ONES_DIGIT], ones_digit);
}

extern const PoketchTask sStopwatchTasks[4];

void PoketchStopwatchGraphics_StartTask(PoketchStopwatchGraphics *graphics, enum StopwatchGraphicsTask taskID)
{
    PoketchTask_Start(sStopwatchTasks, taskID, graphics, graphics->timerState, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchStopwatchGraphics_TaskIsNotActive(PoketchStopwatchGraphics *graphics, enum StopwatchGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchStopwatchGraphics_NoActiveTasks(PoketchStopwatchGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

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

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);

void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);

void Task_FreeGraphics(SysTask *task, void *taskMan);

void UnloadSprites(PoketchStopwatchGraphics *graphics);
