#include "applications/poketch/poketch_task.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "sys_task.h"

#define RGB_TO_GREYSCALE(r, g, b) (((r * 299) + (g * 587) + (b * 114)) / 1000)

#define PLACE_DIGIT(__value, __offset)                                          \
    {                                                                           \
        u32 v2 = ((__value / 4) * 16) + ((__value & 3) * 2);                    \
        bgSrc[0] = v2;                                                          \
        bgSrc[1] = v2 + 1;                                                      \
        bgSrc[2] = v2 + 8;                                                      \
        bgSrc[3] = v2 + 9;                                                      \
        Bg_LoadToTilemapRect(bgConfig, bgLayer, bgSrc, 9 + __offset, 11, 2, 2); \
    }

BOOL AddTaskToActiveList(u32 *activeList, u32 taskId);
void RemoveTaskFromActiveList(u32 *activeList, u32 taskId);

void PoketchTask_InitActiveTaskList(u32 *activeList, u32 numTaskSlots)
{
    activeList[NUM_SLOTS_IDX] = numTaskSlots;
    activeList[VALIDATOR_IDX] = POKETCH_TASK_LIST_VALIDATOR;

    for (u32 slot = 0; slot < numTaskSlots; slot++) {
        activeList[POKETCH_TASK_SLOT_BASE + slot] = POKETCH_EMPTY_TASK;
    }
}

BOOL AddTaskToActiveList(u32 *activeList, u32 taskId)
{
    GF_ASSERT(activeList[VALIDATOR_IDX] == POKETCH_TASK_LIST_VALIDATOR);

    for (u32 slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == POKETCH_EMPTY_TASK) {
            activeList[POKETCH_TASK_SLOT_BASE + slot] = taskId;
            return TRUE;
        }
    }

    return FALSE;
}

void RemoveTaskFromActiveList(u32 *activeList, u32 taskId)
{
    GF_ASSERT(activeList[VALIDATOR_IDX] == POKETCH_TASK_LIST_VALIDATOR);

    for (u32 slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == taskId) {
            activeList[POKETCH_TASK_SLOT_BASE + slot] = POKETCH_EMPTY_TASK;
            return;
        }
    }

    GF_ASSERT(FALSE);
}

BOOL PoketchTask_TaskIsNotActive(u32 *activeList, u32 taskId)
{
    for (u32 slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == taskId) {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL PoketchTask_NoActiveTasks(u32 *activeList)
{
    for (u32 slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] != POKETCH_EMPTY_TASK) {
            return FALSE;
        }
    }

    return TRUE;
}

void PoketchTask_Start(const PoketchTask *appTasks, u32 taskId, void *taskData, const void *constTaskData, u32 *activeTasks, u32 taskPriority, enum HeapID heapID)
{
    for (u32 slot = 0; appTasks[slot].taskId != POKETCH_EMPTY_TASK; slot++) {
        if (appTasks[slot].taskId == taskId) {
            u32 size = sizeof(PoketchTaskManager) + appTasks[slot].extraDataSize;
            PoketchTaskManager *poketchTaskMan = Heap_Alloc(heapID, size);

            if (poketchTaskMan != NULL) {
                if (appTasks[slot].extraDataSize != 0) {
                    poketchTaskMan->extraData = ((u8 *)poketchTaskMan) + sizeof(PoketchTaskManager);
                } else {
                    poketchTaskMan->extraData = NULL;
                }

                if (AddTaskToActiveList(activeTasks, taskId)) {
                    poketchTaskMan->taskData = taskData;
                    poketchTaskMan->poketchTaskState = 0;
                    poketchTaskMan->taskId = taskId;
                    poketchTaskMan->constTaskData = constTaskData;
                    poketchTaskMan->task = SysTask_Start(appTasks[slot].taskFunc, poketchTaskMan, taskPriority);

                    if (poketchTaskMan->task) {
                        appTasks[slot].taskFunc(poketchTaskMan->task, poketchTaskMan);
                    }
                } else {
                    Heap_Free(poketchTaskMan);
                }

                return;
            } else {
                GF_ASSERT(FALSE);
                break;
            }
        }
    }

    GF_ASSERT(FALSE);
}

void PoketchTask_EndTask(u32 *activeList, PoketchTaskManager *taskData)
{
    RemoveTaskFromActiveList(activeList, taskData->taskId);

    SysTask_Done(taskData->task);
    Heap_Free(taskData);
}

void *PoketchTask_GetTaskData(PoketchTaskManager *taskMan)
{
    return taskMan->taskData;
}

const void *PoketchTask_GetConstTaskData(PoketchTaskManager *taskMan)
{
    return taskMan->constTaskData;
}

void *PoketchTask_GetExtraData(PoketchTaskManager *taskMan)
{
    return taskMan->extraData;
}

u32 PoketchTask_GetState(PoketchTaskManager *taskMan)
{
    return taskMan->poketchTaskState;
}

void PoketchTask_IncrementState(PoketchTaskManager *taskMan)
{
    taskMan->poketchTaskState++;
}

void PoketchTask_SetState(PoketchTaskManager *taskMan, u32 state)
{
    taskMan->poketchTaskState = state;
}

void PoketchTask_UpdateTilemap2x2(u16 *tileBuffer, u32 x, u32 y, u32 bufferWidth, u32 tileIdx, u32 tilesetWidth, u32 palette)
{
    palette <<= 12;
    tileBuffer += ((bufferWidth * y) + x);
    tileBuffer[0] = palette | tileIdx;
    tileBuffer[1] = palette | (tileIdx + 1);
    tileBuffer[bufferWidth] = palette | (tileIdx + tilesetWidth);
    tileBuffer[bufferWidth + 1] = palette | (tileIdx + tilesetWidth + 1);
}

void PoketchTask_MapToActivePaletteFromLuminance(u16 *rawData, u32 numPaletteEntries);

void PoketchTask_FillPaletteFromActivePaletteSlot(u32 slot, u32 offset);

void PoketchTask_LoadPokemonIconLuminancePalette(u32 offset);

void PoketchTask_LoadPokemonIcons(u32 offset, const u32 *iconIdxList, u32 numIcons, BOOL isLarge);

void Poketch_ShowUnusedDummyText(BgConfig *bgConfig, u32 number, u32 bgLayer);
