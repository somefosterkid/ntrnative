#include "applications/poketch/dowsing_machine/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_StartRadarPing(SysTask *task, void *taskMan);
static void Task_ShowRadarPing(SysTask *task, void *taskMan);
static void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);
static void Task_ShowNearbyItems(SysTask *task, void *taskMan);

static BOOL SetupSprites(DowsingMachineGraphics *graphics);
static void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
static void HideAllSprites(DowsingMachineGraphics *graphics);
static void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
static BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

BOOL PoketchDowsingMachineGraphics_New(DowsingMachineGraphics **dest, const DowsingMachineData *dowsingData, BgConfig *bgConfig);

BOOL SetupSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_Free(DowsingMachineGraphics *graphics);

extern const PoketchTask sDowsingMachineTasks[4];

void PoketchDowsingMachineGraphics_StartTask(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_TaskIsNotActive(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_NoActiveTasks(DowsingMachineGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_StartRadarPing(SysTask *task, void *taskMan)
{
    static const SysTaskFunc sPingFuncs[] = {
        Task_ShowRadarPing,
        Task_ShowRadarPingRepeat,
        Task_ShowNearbyItems
    };
    DowsingMachineGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const DowsingMachineData *dowsingData = PoketchTask_GetConstTaskData(taskMan);
    u32 *dowsingResult = PoketchTask_GetExtraData(taskMan);

    if (PoketchTask_GetState(taskMan) == 0) {
        graphics->allowAnimations = TRUE;
        *dowsingResult = dowsingData->dowsingResult;
    }

    sPingFuncs[*dowsingResult](task, taskMan);
}

void Task_ShowRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);

void Task_ShowNearbyItems(SysTask *task, void *taskMan);

void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

void HideAllSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_StopAllAnimations(DowsingMachineGraphics *graphics);
