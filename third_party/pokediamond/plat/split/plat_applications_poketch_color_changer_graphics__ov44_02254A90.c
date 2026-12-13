#include "applications/poketch/color_changer/graphics.h"

#include "nitro/fx/fx.h"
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

void SetupSprites(ColorChangerGraphics *graphics, const ColorChangerData *colorData);
static void UnloadSprites(ColorChangerGraphics *graphics);
static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateColor(SysTask *task, void *taskMan);

BOOL PoketchColorChangerGraphics_New(ColorChangerGraphics **dest, const ColorChangerData *colorData, BgConfig *bgConfig);

void SetupSprites(ColorChangerGraphics *graphics, const ColorChangerData *colorData)
{
    static const PoketchAnimation_AnimationData animData = {
        .translation = { FX32_CONST(COLOR_SLIDER_LEFT_X), FX32_CONST(COLOR_SLIDER_Y) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = FALSE
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, color_changer_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchAnimation_LoadSpriteFromNARC(&graphics->spriteData, NARC_INDEX_GRAPHIC__POKETCH, color_changer_cell_NCER_lz, color_changer_anim_NANR_lz, HEAP_ID_POKETCH_APP);
    graphics->sprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->spriteData);
    PoketchAnimation_SetSpritePosition(graphics->sprite, (COLOR_SLIDER_LEFT_X + (COLOR_SLIDER_WIDTH * colorData->color)) << FX32_SHIFT, FX32_CONST(COLOR_SLIDER_Y));
}

void UnloadSprites(ColorChangerGraphics *graphics);

void PoketchColorChangerGraphics_Free(ColorChangerGraphics *graphics);

extern const PoketchTask sColorChangerTasks[4];

void PoketchColorChangerGraphics_StartTask(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID);

BOOL PoketchColorChanger_TaskIsNotActive(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID);

BOOL PoketchColorChangerGraphics_NoActiveTasks(ColorChangerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateColor(SysTask *task, void *taskMan);
