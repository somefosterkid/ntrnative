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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_StartRadarPing(SysTask *task, void *taskMan);
void Task_ShowRadarPing(SysTask *task, void *taskMan);
void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);
void Task_ShowNearbyItems(SysTask *task, void *taskMan);

BOOL SetupSprites(DowsingMachineGraphics *graphics);
void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
void HideAllSprites(DowsingMachineGraphics *graphics);
void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

BOOL PoketchDowsingMachineGraphics_New(DowsingMachineGraphics **dest, const DowsingMachineData *dowsingData, BgConfig *bgConfig);

BOOL SetupSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_Free(DowsingMachineGraphics *graphics);

const PoketchTask sDowsingMachineTasks[] = {
    { DOWSING_MACHINE_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { DOWSING_MACHINE_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { DOWSING_MACHINE_GRAPHICS_START_PING, Task_StartRadarPing, sizeof(u32) },
    { 0 }
};

void PoketchDowsingMachineGraphics_StartTask(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_TaskIsNotActive(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_NoActiveTasks(DowsingMachineGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_StartRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);

void Task_ShowNearbyItems(SysTask *task, void *taskMan);

void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

void HideAllSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_StopAllAnimations(DowsingMachineGraphics *graphics);
