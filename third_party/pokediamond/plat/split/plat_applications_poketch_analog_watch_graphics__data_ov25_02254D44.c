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

const PoketchTask sAnalogWatchTasks[] = {
    { ANALOG_WATCH_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { ANALOG_WATCH_GRAPHICS_TIME, Task_UpdateTime, 0 },
    { ANALOG_WATCH_GRAPHICS_BRIGHTNESS, Task_UpdateBrightness, 0 },
    { ANALOG_WATCH_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { 0 },
};

void PoketchAnalogWatchGraphics_StartTask(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_TaskIsNotActive(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_NoActiveTasks(AnalogWatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_UpdateTime(SysTask *task, void *taskMan);

void Task_UpdateBrightness(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateClockHandSprites(AnalogWatchGraphics *graphics);

BOOL SetupSprites(AnalogWatchGraphics *graphics);

void UnloadSprites(AnalogWatchGraphics *graphics);
