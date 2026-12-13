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

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);

void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup)
{
    u16 *tilemapBuffer;
    u32 x, y;
    u16 buttonStartTile;

    tilemapBuffer = Bg_GetTilemapBuffer(bgConfig, BG_LAYER_SUB_2);
    tilemapBuffer += (9 * 32) + 9;
    // There's two columns of filler in the Button tile graphics file
    buttonStartTile = (buttonTileGroup * BUTTON_WIDTH_TILES) + 2;

    for (y = 0; y < BUTTON_HEIGHT_TILES; y++) {
        for (x = 0; x < BUTTON_WIDTH_TILES; x++) {
            tilemapBuffer[x] = buttonStartTile + x;
            tilemapBuffer[BUTTON_WIDTH_TILES * 2 - 1 - x] = ((buttonStartTile + x) | GX_SCRFMT_TEXT_HF_MASK);
        }

        tilemapBuffer += 32;
        buttonStartTile += (BUTTON_WIDTH_TILES * 7) + 2;
    }
}

void Task_FreeGraphics(SysTask *task, void *taskMan)
{
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    u32 taskState = PoketchTask_GetState(taskMan);

    switch (taskState) {
    case 0:
        UnloadSprites(graphics);
        PoketchTask_IncrementState(taskMan);
    case 1:
        PoketchAnimation_FreeSpriteData(&(graphics->voltorbSprites));
        PoketchAnimation_FreeSpriteData(&(graphics->digitSprites));
        Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
        SysTask_Done(graphics->timerUpdateTask);
        graphics->timerUpdateTask = NULL;
        EndTask(taskMan);
        break;
    }
}

void UnloadSprites(PoketchStopwatchGraphics *graphics)
{
    for (u32 i = 0; i < 9; i++) {
        PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->animSpriteData[i]);
    }
}
