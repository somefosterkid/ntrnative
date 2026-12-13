#include "applications/poketch/link_searcher/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "res/text/bank/poketch_link_searcher.h"

#define SPRITE_DS           0
#define SPRITE_WIFI_BARS    1
#define SPRITE_ERROR_BUBBLE 2
#define SPRITE_CONNECTED    3

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);
static void UnloadSprites(LinkSearcherGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ShowIntroScreen(SysTask *task, void *taskMan);
static void Task_Searching(SysTask *task, void *taskMan);
static void Task_ShowUnusableError(SysTask *task, void *taskMan);
static void Task_ShowDontMoveError(SysTask *task, void *taskMan);
static void Task_ShowResults(SysTask *task, void *taskMan);
static void Task_Unused(SysTask *task, void *taskMan);

static void PrintIntroMessage(LinkSearcherGraphics *graphics);
static void PrintSearchingMessage(LinkSearcherGraphics *graphics);
static void PrintUnusableError(LinkSearcherGraphics *graphics);
static void PrintDontMoveError(LinkSearcherGraphics *graphics);
static void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);

BOOL PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig);

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results)
{
    static const PoketchAnimation_AnimationData animData[] = {
        [SPRITE_DS] = {
            .translation = { FX32_CONST(112), FX32_CONST(150) },
            .animIdx = 3,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_WIFI_BARS] = {
            .translation = { FX32_CONST(112), FX32_CONST(102) },
            .animIdx = 1,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_ERROR_BUBBLE] = {
            .translation = { FX32_CONST(112), FX32_CONST(102) },
            .animIdx = 2,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_CONNECTED] = {
            .translation = { FX32_CONST(112), FX32_CONST(150) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
    };
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, link_searcher_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->spriteData, NARC_INDEX_GRAPHIC__POKETCH, link_searcher_cell_NCER_lz, link_searcher_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    for (int i = 0; i < NUM_SPRITES; i++) {
        graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->spriteData);
    }

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], TRUE);
}

void UnloadSprites(LinkSearcherGraphics *graphics);

extern const PoketchTask sLinkSearcherTasks[9];

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ShowIntroScreen(SysTask *task, void *taskMan);

void Task_Searching(SysTask *task, void *taskMan);

void Task_ShowUnusableError(SysTask *task, void *taskMan);

void Task_ShowDontMoveError(SysTask *task, void *taskMan);

void Task_ShowResults(SysTask *task, void *taskMan);

void Task_Unused(SysTask *task, void *taskMan);

void PrintIntroMessage(LinkSearcherGraphics *graphics);

void PrintSearchingMessage(LinkSearcherGraphics *graphics);

void PrintUnusableError(LinkSearcherGraphics *graphics);

void PrintDontMoveError(LinkSearcherGraphics *graphics);

void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);
