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

BOOL PoketchTrainerCounterGraphics_New(TrainerCounterGraphics **dest, const TrainerCounterData *chainData, BgConfig *bgConfig);

void PoketchTrainerCounterGraphics_Free(TrainerCounterGraphics *graphics);

extern const PoketchTask sTrainerCounterTasks[5];

void PoketchTrainerCounterGraphics_StartTask(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_TaskIsNotActive(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_NoActiveTasks(TrainerCounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    UnloadSprites(graphics);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_RefreshActiveChain(SysTask *task, void *taskMan)
{
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TrainerCounterData *chainData = PoketchTask_GetConstTaskData(taskMan);

    if (chainData->activeSpecies) {
        u32 spriteIdx = PokeIconSpriteIndex(chainData->activeSpecies, FALSE, 0);

        PoketchTask_LoadPokemonIcons(graphics->monIconTileOffset, &spriteIdx, 1, TRUE);
        PoketchAnimation_SetCParam(graphics->sprites[0], 1 + PokeIconPaletteIndex(chainData->activeSpecies, 0, FALSE));
        UpdateChainCountDigits(&graphics->sprites[NUM_POKE_ICONS], chainData->activeChain);
    } else {
        PoketchAnimation_HideSprite(graphics->sprites[0], TRUE);

        for (int i = 0; i < DIGITS_PER_CHAIN; i++) {
            PoketchAnimation_HideSprite(graphics->sprites[NUM_POKE_ICONS + i], TRUE);
        }
    }

    EndTask(taskMan);
}

void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);

void UnloadSprites(TrainerCounterGraphics *graphics);

void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);
