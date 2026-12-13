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

void Task_HandleInactiveTimerGraphics(SysTask *task, void *taskMan)
{
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->animSpriteData[BUTTON_SPRITES], TRUE);
    UpdateButtonTiles(graphics->bgConfig, BUTTON_UNPRESSED);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_HandleTimerTransition(SysTask *task, void *taskMan)
{
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->animSpriteData[BUTTON_SPRITES], FALSE);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 11);
    UpdateButtonTiles(graphics->bgConfig, BUTTON_PRESSED);

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
    EndTask(taskMan);
}

void Task_HandleActiveTimer(SysTask *task, void *taskMan)
{
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    if (timerState->buttonSequence != 2) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 12);
        UpdateButtonTiles(graphics->bgConfig, BUTTON_UNPRESSED);
        Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        break;
    }
}

void Task_HandleBeginButtonBlinking(SysTask *task, void *taskMan)
{
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    ButtonBlinkManager *blinkManager = PoketchTask_GetExtraData(taskMan);

    if (timerState->buttonSequence != 3) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        blinkManager->frameCount = 6;
        blinkManager->buttonTileGroup = BUTTON_BLINKING_BRIGHT;
        blinkManager->blinkState = 0;

        PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 13);
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (UpdateBlinkState(blinkManager, 6)) {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
            UpdateButtonTiles(graphics->bgConfig, blinkManager->buttonTileGroup);
            Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        }
        break;
    }
}

void Task_HandleSpeedUpButtonBlinking(SysTask *task, void *taskMan)
{
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    ButtonBlinkManager *blinkManager = PoketchTask_GetExtraData(taskMan);

    if (timerState->buttonSequence != 4) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        blinkManager->frameCount = 3;
        blinkManager->buttonTileGroup = BUTTON_BLINKING_BRIGHT;
        blinkManager->blinkState = 0;

        PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 14);
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (UpdateBlinkState(blinkManager, 3)) {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
            UpdateButtonTiles(graphics->bgConfig, blinkManager->buttonTileGroup);
            Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        }
        break;
    }
}

void Task_BeginExplosion(SysTask *task, void *taskMan)
{
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    ButtonBlinkManager *blinkManager = PoketchTask_GetExtraData(taskMan);

    if (timerState->buttonSequence != 5) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        blinkManager->frameCount = 0;
        blinkManager->blinkState = 0;
        PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 15);
        UpdateButtonTiles(graphics->bgConfig, BUTTON_EXPLODING_PRESSED);
        Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_006_sseq);
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (++(blinkManager->frameCount) > 2) {
            blinkManager->frameCount = 0;
            blinkManager->blinkState ^= 1;
            blinkManager->buttonTileGroup = BUTTON_EXPLODING_PRESSED + blinkManager->blinkState;
            UpdateButtonTiles(graphics->bgConfig, blinkManager->buttonTileGroup);
            Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        }
        break;
    }
}

void Task_PostResetBlinkingAnimation(SysTask *task, void *taskMan)
{
    const TimerState *timerState = PoketchTask_GetConstTaskData(taskMan);
    PoketchStopwatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    ButtonBlinkManager *blinkManager = PoketchTask_GetExtraData(taskMan);

    if (timerState->buttonSequence != 6) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[BUTTON_SPRITES], 16);
        UpdateButtonTiles(graphics->bgConfig, BUTTON_EXPLODING_UNPRESSED);
        Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
        PoketchTask_IncrementState(taskMan);
        blinkManager->frameCount = 0;
    case 1:
        if (++blinkManager->frameCount > 80) {
            EndTask(taskMan);
        }
        break;
    }
}

BOOL UpdateBlinkState(ButtonBlinkManager *blinkManager, u32 framesPerBlinkState);

void UpdateButtonTiles(BgConfig *bgConfig, enum ButtonTileGroup buttonTileGroup);

void Task_FreeGraphics(SysTask *task, void *taskMan);

void UnloadSprites(PoketchStopwatchGraphics *graphics);
