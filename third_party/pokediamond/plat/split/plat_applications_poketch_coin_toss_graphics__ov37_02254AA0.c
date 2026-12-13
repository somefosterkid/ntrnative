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
static void UnloadSprites(CoinTossGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_TossCoin(SysTask *task, void *taskMan);

BOOL PoketchCoinTossGraphics_New(CoinTossGraphics **dest, const CoinTossResult *coin, BgConfig *bgConfig);

void SetupSprites(CoinTossGraphics *graphics)
{
    static const PoketchAnimation_AnimationData animationData = {
        .translation = { FX32_CONST(COIN_REST_POSITION_X), FX32_CONST(COIN_REST_POSITION_Y) },
        .animIdx = ANIM_INDEX_HEADS,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = FALSE,
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, coin_toss_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->animData, NARC_INDEX_GRAPHIC__POKETCH, coin_toss_cell_NCER_lz, coin_toss_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    graphics->sprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animationData, &graphics->animData);

    if (!graphics->coin->isHeads) {
        PoketchAnimation_UpdateAnimationIdx(graphics->sprite, ANIM_INDEX_TAILS);
    }
}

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
