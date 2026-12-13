#include "applications/poketch/analog_watch/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *graphics);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_UpdateTime(SysTask *task, void *taskMan);
void Task_UpdateBrightness(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_Empty(SysTask *task, void *taskMan);

BOOL SetupSprites(AnalogWatchGraphics *graphics);
void UpdateClockHandSprites(AnalogWatchGraphics *graphics);
void UnloadSprites(AnalogWatchGraphics *graphics);

BOOL PoketchAnalogWatch_New(AnalogWatchGraphics **dest, const AnalogWatchData *watchData, BgConfig *bgConfig);

void PoketchAnalogWatchGraphics_Free(AnalogWatchGraphics *graphics);

void Task_Empty(SysTask *task, void *taskMan);

extern const PoketchTask sAnalogWatchTasks[5];

void PoketchAnalogWatchGraphics_StartTask(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_TaskIsNotActive(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_NoActiveTasks(AnalogWatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_UpdateTime(SysTask *task, void *taskMan)
{
    AnalogWatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    UpdateClockHandSprites(graphics);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_UpdateBrightness(SysTask *task, void *taskMan)
{
    AnalogWatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    if (graphics->watchData->isBright) {
        PoketchGraphics_LoadActiveBacklightPalette(0, 0);
    } else {
        PoketchGraphics_LoadActivePalette(0, 0);
    }

    EndTask(taskMan);
}

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    AnalogWatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void UpdateClockHandSprites(AnalogWatchGraphics *graphics)
{
    u32 animIdx;

    CP_SetDiv32_32(graphics->watchData->time.hour, 10);

    // Hour hand - index changes every 2 minutes, 360 possible positions
    animIdx = 60 + ((graphics->watchData->time.hour % 12) * 30) + (graphics->watchData->time.minute / 2);
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[0], animIdx);

    // Minute hand
    animIdx = 0 + graphics->watchData->time.minute;
    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[1], animIdx);
}

BOOL SetupSprites(AnalogWatchGraphics *graphics);

void UnloadSprites(AnalogWatchGraphics *graphics);
