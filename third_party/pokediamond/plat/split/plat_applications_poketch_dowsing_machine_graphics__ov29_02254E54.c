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

extern const PoketchTask sDowsingMachineTasks[4];

void PoketchDowsingMachineGraphics_StartTask(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_TaskIsNotActive(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_NoActiveTasks(DowsingMachineGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_StartRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPing(SysTask *task, void *taskMan)
{
    DowsingMachineGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const DowsingMachineData *dowsingData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchAnimation_SetSpritePosition(graphics->radarSprite, dowsingData->touchX << FX32_SHIFT, dowsingData->touchY << FX32_SHIFT);
        PoketchAnimation_HideSprite(graphics->radarSprite, FALSE);
        PoketchAnimation_UpdateAnimationIdx(graphics->radarSprite, 0);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (graphics->allowAnimations == FALSE) {
            HideAllSprites(graphics);
            EndTask(taskMan);
            break;
        }

        if (PoketchAnimation_AnimationInactive(graphics->radarSprite)) {
            HideAllSprites(graphics);
            EndTask(taskMan);
        }
        break;
    }
}

void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan)
{
    DowsingMachineGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const DowsingMachineData *dowsingData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchAnimation_SetSpritePosition(graphics->radarSprite, dowsingData->touchX << FX32_SHIFT, dowsingData->touchY << FX32_SHIFT);
        PoketchAnimation_UpdateAnimationIdx(graphics->radarSprite, 0);
        PoketchAnimation_HideSprite(graphics->radarSprite, FALSE);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (graphics->allowAnimations == FALSE) {
            HideAllSprites(graphics);
            EndTask(taskMan);
            break;
        }

        if (PoketchAnimation_AnimationInactive(graphics->radarSprite)) {
            PoketchAnimation_UpdateAnimationIdx(graphics->radarSprite, 0);
        }
        break;
    }
}

void Task_ShowNearbyItems(SysTask *task, void *taskMan)
{
    DowsingMachineGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const DowsingMachineData *dowsingData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        SetItemSpritePositions(graphics, dowsingData);
        PoketchAnimation_SetSpritePosition(graphics->radarSprite, dowsingData->touchX << FX32_SHIFT, dowsingData->touchY << FX32_SHIFT);
        PoketchAnimation_UpdateAnimationIdx(graphics->radarSprite, 0);
        PoketchAnimation_HideSprite(graphics->radarSprite, FALSE);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (graphics->allowAnimations == FALSE) {
            HideAllSprites(graphics);
            EndTask(taskMan);
            return;
        }

        if (PoketchAnimation_AnimationInactive(graphics->radarSprite)) {
            ShowNearbyItems(graphics, dowsingData);
            PoketchTask_IncrementState(taskMan);
        }
        break;
    case 2:
        if (graphics->allowAnimations == FALSE) {
            HideAllSprites(graphics);
            EndTask(taskMan);
            return;
        }

        if (CheckItemAnimationComplete(graphics)) {
            PoketchAnimation_UpdateAnimationIdx(graphics->radarSprite, 0);
            PoketchTask_SetState(taskMan, 1);
        }
        break;
    }
}

void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData)
{
    for (u32 i = 0; i < dowsingData->itemCount; i++) {
        PoketchAnimation_SetSpritePosition(graphics->itemSprites[i], dowsingData->itemPositions[i].x << FX32_SHIFT, dowsingData->itemPositions[i].y << FX32_SHIFT);
    }
}

void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData)
{
    for (u32 i = 0; i < dowsingData->itemCount; i++) {
        u32 range = 1 + dowsingData->itemPositions[i].range;

        if (range >= 3) {
            range = 3;
        }

        PoketchAnimation_HideSprite(graphics->itemSprites[i], FALSE);
        PoketchAnimation_UpdateAnimationIdx(graphics->itemSprites[i], range);
    }
}

BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics)
{
    return PoketchAnimation_AnimationInactive(graphics->itemSprites[0]);
}

void HideAllSprites(DowsingMachineGraphics *graphics)
{
    PoketchAnimation_HideSprite(graphics->radarSprite, TRUE);

    for (int i = 0; i < MAX_DOWSING_ITEMS; i++) {
        PoketchAnimation_HideSprite(graphics->itemSprites[i], TRUE);
    }
}

void PoketchDowsingMachineGraphics_StopAllAnimations(DowsingMachineGraphics *graphics)
{
    HideAllSprites(graphics);
    graphics->allowAnimations = FALSE;
}
