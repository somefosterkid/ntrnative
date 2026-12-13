#include "applications/poketch/pokemon_history/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "pokemon_icon.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"

#define MON_ANIM_DATA(r, c)                                        \
    {                                                              \
        .translation = { FX32_CONST(48 + HISTORY_ICON_STEP_X * c), \
            FX32_CONST(48 + HISTORY_ICON_STEP_Y * r) },            \
        .animIdx = 4,                                              \
        .flip = NNS_G2D_RENDERERFLIP_NONE,                         \
        .oamPriority = 2,                                          \
        .priority = MAX_HISTORY_SIZE - (4 * r) - c,                \
        .hasAffineTransform = TRUE,                                \
    }

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void SetupSprites(PokemonHistoryGraphics *graphics, const HistoryData *history);
void UnloadSprites(PokemonHistoryGraphics *graphics);

BOOL PoketchPokemonHistoryGraphics_New(PokemonHistoryGraphics **dest, const HistoryData *history, BgConfig *bgConfig)
{
    PokemonHistoryGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PokemonHistoryGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, POKEMON_HISTORY_TASK_SLOTS);
        graphics->history = history;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchPokemonHistoryGraphics_Free(PokemonHistoryGraphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

extern const PoketchTask sPokemonHistoryTasks[3];

void PoketchPokemonHistoryGraphics_StartTask(PokemonHistoryGraphics *graphics, enum PokemonHistoryGraphicsTask taskID)
{
    PoketchTask_Start(sPokemonHistoryTasks, taskID, graphics, graphics->history, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchPokemonHistoryGraphics_TaskIsNotActive(PokemonHistoryGraphics *graphics, enum PokemonHistoryGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchPokemonHistoryGraphics_NoActiveTasks(PokemonHistoryGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    PokemonHistoryGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void SetupSprites(PokemonHistoryGraphics *graphics, const HistoryData *history);

void UnloadSprites(PokemonHistoryGraphics *graphics);
