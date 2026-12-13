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

BOOL PoketchDowsingMachineGraphics_New(DowsingMachineGraphics **dest, const DowsingMachineData *dowsingData, BgConfig *bgConfig)
{
    DowsingMachineGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(DowsingMachineGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, DOWSING_MACHINE_TASK_SLOTS);

        graphics->dowsingData = dowsingData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->allowAnimations = FALSE;
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->radarSprite = NULL;

        for (int i = 0; i < MAX_DOWSING_ITEMS; i++) {
            graphics->itemSprites[i] = NULL;
        }

        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}

BOOL SetupSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_Free(DowsingMachineGraphics *graphics);

extern const PoketchTask sDowsingMachineTasks[4];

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
