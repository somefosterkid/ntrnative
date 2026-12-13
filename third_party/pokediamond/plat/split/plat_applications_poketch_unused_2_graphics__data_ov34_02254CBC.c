#include "applications/poketch/unused/2/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_PressButton(SysTask *task, void *taskMan);
void Task_ReleaseButton(SysTask *task, void *taskMan);
void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed);

BOOL PoketchUnusedApp2Graphics_New(UnusedApp2Graphics **dest, const Unused2Data *data, BgConfig *bgConfig);

void PoketchUnusedApp2Graphics_Free(UnusedApp2Graphics *graphics);

const PoketchTask sUnusedApp2Tasks[] = {
    { 0, Task_DrawBackground, 0 },
    { 1, Task_FreeBackground, 0 },
    { 2, Task_PressButton, 0 },
    { 3, Task_ReleaseButton, 0 },
    { 0 }
};

void PoketchUnusedApp2Graphics_StartTask(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_TaskIsNotActive(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_NoActiveTasks(UnusedApp2Graphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_PressButton(SysTask *task, void *taskMan);

void Task_ReleaseButton(SysTask *task, void *taskMan);

void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed);
