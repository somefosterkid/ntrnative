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

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshActiveChain(SysTask *task, void *taskMan);

void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);

void UnloadSprites(TrainerCounterGraphics *graphics)
{
    for (int i = 0; i < NUM_SPRITES; i++) {
        if (graphics->sprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprites[i]);
            graphics->sprites[i] = NULL;
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->monData);
    PoketchAnimation_FreeSpriteData(&graphics->digitData);
}

void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength)
{
    int digit;
    BOOL numberStarted = FALSE;

    if (chainLength > 999) {
        chainLength = 999;
    }

    for (int i = 0, divisor = 100; i < DIGITS_PER_CHAIN; i++, divisor /= 10) {
        digit = chainLength / divisor;

        if (numberStarted == TRUE || digit != 0 || i == 2) {
            PoketchAnimation_UpdateAnimationIdx(*sprites, digit);
            numberStarted = TRUE;
        } else {
            PoketchAnimation_HideSprite(*sprites, TRUE);
        }

        chainLength -= (digit * divisor);
        sprites++;
    }
}
