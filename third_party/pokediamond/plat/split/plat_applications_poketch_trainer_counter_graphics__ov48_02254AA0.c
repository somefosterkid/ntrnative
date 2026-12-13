#include "applications/poketch/trainer_counter/graphics.h"

#include <nitro.h>

#include "struct_defs/radar_chain_records.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "pokemon_icon.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_RefreshActiveChain(SysTask *task, void *taskMan);
void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);
void UnloadSprites(TrainerCounterGraphics *graphics);
void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);

BOOL PoketchTrainerCounterGraphics_New(TrainerCounterGraphics **dest, const TrainerCounterData *chainData, BgConfig *bgConfig)
{
    TrainerCounterGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(TrainerCounterGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTask, TRAINER_COUNTER_TASK_SLOTS);
        graphics->chainData = chainData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchTrainerCounterGraphics_Free(TrainerCounterGraphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

extern const PoketchTask sTrainerCounterTasks[5];

void PoketchTrainerCounterGraphics_StartTask(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID)
{
    PoketchTask_Start(sTrainerCounterTasks, taskID, graphics, graphics->chainData, graphics->activeTask, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchTrainerCounterGraphics_TaskIsNotActive(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTask, taskID);
}

BOOL PoketchTrainerCounterGraphics_NoActiveTasks(TrainerCounterGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTask);
}

void EndTask(PoketchTaskManager *taskMan)
{
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTask, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshActiveChain(SysTask *task, void *taskMan);

void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);

void UnloadSprites(TrainerCounterGraphics *graphics);

void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);
