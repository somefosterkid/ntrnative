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

#define ANIM_INDEX_SPINNING 0
#define ANIM_INDEX_HEADS    1
#define ANIM_INDEX_TAILS    2

#if defined(SDK_PORT) || defined(NONMATCHING)
fx32 sInitalSpeed __asm__("dp_plat_applications_poketch_coin_toss_graphics_sInitalSpeed") __attribute__((weak)) = 0;
#else
static fx32 sInitalSpeed = 0;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
fx32 sAcceleration __asm__("dp_plat_applications_poketch_coin_toss_graphics_sAcceleration") __attribute__((weak)) = 0;
#else
static fx32 sAcceleration = 0;
#endif

void SetupSprites(CoinTossGraphics *graphics);
static void UnloadSprites(CoinTossGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_TossCoin(SysTask *task, void *taskMan);

BOOL PoketchCoinTossGraphics_New(CoinTossGraphics **dest, const CoinTossResult *coin, BgConfig *bgConfig)
{
    CoinTossGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(CoinTossGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, COIN_TOSS_TASK_SLOTS);
        graphics->coin = coin;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        SetupSprites(graphics);

        sInitalSpeed = FX32_CONST(-10.5f);
        sAcceleration = FX32_CONST(0.6875f);
        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}

void SetupSprites(CoinTossGraphics *graphics);

void UnloadSprites(CoinTossGraphics *graphics);

void PoketchCoinTossGraphics_Free(CoinTossGraphics *graphics);

extern const PoketchTask sCoinTossTasks[4];

void PoketchCoinTossGraphics_StartTask(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_TaskIsNotActive(CoinTossGraphics *graphics, enum CoinTossGraphicsTask taskID);

BOOL PoketchCoinTossGraphics_NoActiveTasks(CoinTossGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_TossCoin(SysTask *task, void *taskMan);
