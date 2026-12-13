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

const PoketchTask sTrainerCounterTasks[] = {
    { TRAINER_COUNTER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { TRAINER_COUNTER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { TRAINER_COUNTER_GRAPHICS_REFRESH, Task_RefreshActiveChain, 0 },
    { TRAINER_COUNTER_GRAPHICS_PLAY_CRY, Task_PlayCry, 0 },
    { 0 }
};

void PoketchTrainerCounterGraphics_StartTask(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_TaskIsNotActive(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_NoActiveTasks(TrainerCounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshActiveChain(SysTask *task, void *taskMan);

void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);

void UnloadSprites(TrainerCounterGraphics *graphics);

void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);
