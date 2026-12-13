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

BOOL PoketchPokemonHistoryGraphics_New(PokemonHistoryGraphics **dest, const HistoryData *history, BgConfig *bgConfig);

void PoketchPokemonHistoryGraphics_Free(PokemonHistoryGraphics *graphics);

extern const PoketchTask sPokemonHistoryTasks[3];

void PoketchPokemonHistoryGraphics_StartTask(PokemonHistoryGraphics *graphics, enum PokemonHistoryGraphicsTask taskID);

BOOL PoketchPokemonHistoryGraphics_TaskIsNotActive(PokemonHistoryGraphics *graphics, enum PokemonHistoryGraphicsTask taskID);

BOOL PoketchPokemonHistoryGraphics_NoActiveTasks(PokemonHistoryGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void SetupSprites(PokemonHistoryGraphics *graphics, const HistoryData *history);

void UnloadSprites(PokemonHistoryGraphics *graphics)
{
    for (int i = 0; i < MAX_HISTORY_SIZE; i++) {
        if (graphics->sprites[i] != NULL) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprites[i]);
            graphics->sprites[i] = NULL;
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->spriteData);
}
