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

#if defined(SDK_PORT) || defined(NONMATCHING)
extern fx32 sInitalSpeed __asm__("dp_plat_applications_poketch_coin_toss_graphics_sInitalSpeed");
#else
extern fx32 sInitalSpeed;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern fx32 sAcceleration __asm__("dp_plat_applications_poketch_coin_toss_graphics_sAcceleration");
#else
extern fx32 sAcceleration;
#endif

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

extern const PoketchTask sCoinTossTasks[4];

void PoketchCoinTossGraphics_StartTask(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_TaskIsNotActive(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_NoActiveTasks(CoinTossGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    CoinTossGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->killCoinTask = TRUE;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (PoketchCoinTossGraphics_TaskIsNotActive(graphics, COIN_TOSS_GRAPHICS_TOSS_COIN)) {
            Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
            EndTask(taskMan);
        }
        break;
    }
}

void Task_TossCoin(SysTask *task, void *taskMan);
