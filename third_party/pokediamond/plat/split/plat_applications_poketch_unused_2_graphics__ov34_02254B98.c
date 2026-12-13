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

extern const PoketchTask sUnusedApp2Tasks[5];

void PoketchUnusedApp2Graphics_StartTask(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_TaskIsNotActive(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_NoActiveTasks(UnusedApp2Graphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    UnusedApp2Graphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_PressButton(SysTask *task, void *taskMan)
{
    UnusedApp2Graphics *graphics = PoketchTask_GetTaskData(taskMan);
    const Unused2Data *data = PoketchTask_GetConstTaskData(taskMan);

    UpdateButtonPosition(graphics, data->pressedButtonID, data->buttonUnlocked[data->pressedButtonID], TRUE);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_ReleaseButton(SysTask *task, void *taskMan)
{
    UnusedApp2Graphics *graphics = PoketchTask_GetTaskData(taskMan);
    const Unused2Data *data = PoketchTask_GetConstTaskData(taskMan);

    UpdateButtonPosition(graphics, data->pressedButtonID, data->buttonUnlocked[data->pressedButtonID], FALSE);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed);
