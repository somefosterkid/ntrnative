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

static void SetupSprites(CoinTossGraphics *graphics);
static void UnloadSprites(CoinTossGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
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

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_TossCoin(SysTask *task, void *taskMan)
{
    CoinTossGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const CoinTossResult *coin = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_DENSI09_sseq);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprite, ANIM_INDEX_SPINNING);
        graphics->coinY = FX32_CONST(COIN_REST_POSITION_Y);
        graphics->coinSpeed = sInitalSpeed;
        graphics->killCoinTask = FALSE;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (graphics->killCoinTask) {
            EndTask(taskMan);
            return;
        }

        graphics->coinY += graphics->coinSpeed;
        graphics->coinSpeed += sAcceleration;

        if (graphics->coinSpeed > 0 && graphics->coinY >= FX32_CONST(COIN_REST_POSITION_Y)) {
            graphics->coinSpeed = -((graphics->coinSpeed * 56) / 100);

            if (graphics->coinSpeed < FX32_CONST(-2)) {
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_DENSI10_sseq);
                graphics->coinY = FX32_CONST(COIN_REST_POSITION_Y);
            } else {
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_DENSI10_sseq);
                PoketchAnimation_UpdateAnimationIdx(graphics->sprite, coin->isHeads ? ANIM_INDEX_HEADS : ANIM_INDEX_TAILS);
                graphics->coinY = FX32_CONST(COIN_REST_POSITION_Y);
                PoketchTask_IncrementState(taskMan);
            }
        }

        PoketchAnimation_SetSpritePosition(graphics->sprite, FX32_CONST(COIN_REST_POSITION_X), graphics->coinY);
        break;
    case 2:
        EndTask(taskMan);
    }
}
