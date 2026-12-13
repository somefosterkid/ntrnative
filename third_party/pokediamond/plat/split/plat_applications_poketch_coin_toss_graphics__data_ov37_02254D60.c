#include "applications/poketch/coin_toss/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ANIM_INDEX_SPINNING 0
#define ANIM_INDEX_HEADS    1
#define ANIM_INDEX_TAILS    2

extern fx32 sInitalSpeed;
extern fx32 sAcceleration;

void SetupSprites(CoinTossGraphics *graphics);
void UnloadSprites(CoinTossGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_TossCoin(SysTask *task, void *taskMan);

BOOL PoketchCoinTossGraphics_New(CoinTossGraphics **dest, const CoinTossResult *coin, BgConfig *bgConfig);

void SetupSprites(CoinTossGraphics *graphics);

void UnloadSprites(CoinTossGraphics *graphics);

void PoketchCoinTossGraphics_Free(CoinTossGraphics *graphics);

const PoketchTask sCoinTossTasks[] = {
    { COIN_TOSS_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { COIN_TOSS_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { COIN_TOSS_GRAPHICS_TOSS_COIN, Task_TossCoin, 0 },
    { 0 }
};

void PoketchCoinTossGraphics_StartTask(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_TaskIsNotActive(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_NoActiveTasks(CoinTossGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_TossCoin(SysTask *task, void *taskMan);
