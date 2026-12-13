#include "applications/poketch/backlight_toggle/graphics.h"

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

void SetupSprites(BacklightToggleGraphics *graphics, const BacklightData *backlight);
static void UnloadSprites(BacklightToggleGraphics *graphics);
static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateSwitch(SysTask *task, void *taskMan);

BOOL PoketchBacklightToggleGraphics_New(BacklightToggleGraphics **dest, const BacklightData *backlight, BgConfig *bgConfig);

void PoketchBacklightToggleGraphics_Free(BacklightToggleGraphics *graphics);

void SetupSprites(BacklightToggleGraphics *graphics, const BacklightData *backlight)
{
    static const PoketchAnimation_AnimationData animData = {
        .translation = { FX32_CONST(112), FX32_CONST(104) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = FALSE,
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, backlight_toggle_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->sprite, NARC_INDEX_GRAPHIC__POKETCH, backlight_toggle_cell_NCER_lz, backlight_toggle_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    graphics->animation = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->sprite);

    if (!backlight->isOn) {
        PoketchAnimation_UpdateAnimationIdx(graphics->animation, 1);
    }
}

void UnloadSprites(BacklightToggleGraphics *graphics);

extern const PoketchTask sBacklightToggleGraphicsTasks[4];

void PoketchBacklightToggleGraphics_StartTask(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklighToggleGraphics_TaskIsNotActive(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklightToggle_NoActiveTasks(BacklightToggleGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateSwitch(SysTask *task, void *taskMan);
