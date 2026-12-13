#include "applications/poketch/pedometer/graphics.h"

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

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);
static void UnloadSprites(PedometerGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateButtonSprite(SysTask *task, void *taskMan);
static void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);

BOOL PoketchPedometerGraphics_New(PedometerGraphics **dest, const PedometerData *pedometerData, BgConfig *bgConfig);

void PoketchPedometerGraphics_Free(PedometerGraphics *graphics);

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData)
{
    static const PoketchAnimation_AnimationData buttonAnimData = {
        .translation = { FX32_CONST(114), FX32_CONST(128) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = FALSE,
    };
    static const PoketchAnimation_AnimationData digitsAnimData = {
        .translation = { 0 },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = FALSE,
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, digits_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, pedometer_NCGR_lz, DS_SCREEN_SUB, POKETCH_DIGITS_NCGR_NUM_TILES * TILE_SIZE_4BPP, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchAnimation_LoadSpriteFromNARC(&graphics->buttonSprites, NARC_INDEX_GRAPHIC__POKETCH, pedometer_cell_NCER_lz, pedometer_anim_NANR_lz, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->digitSprites, NARC_INDEX_GRAPHIC__POKETCH, digits_cell_NCER_lz, digits_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    graphics->buttonAnimation = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &buttonAnimData, &graphics->buttonSprites);
    PoketchAnimation_SetSpriteCharNo(graphics->buttonAnimation, POKETCH_DIGITS_NCGR_NUM_TILES);

    for (int i = 0; i < NUM_DIGITS; i++) {
        graphics->digitsAnimation[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &digitsAnimData, &graphics->digitSprites);
        PoketchAnimation_SetSpritePosition(graphics->digitsAnimation[i], FX32_CONST(80) + FX32_CONST(16) * i, FX32_CONST(64));
    }

    UpdateDigitSprites(graphics, pedometerData);
}

void UnloadSprites(PedometerGraphics *graphics);

extern const PoketchTask sPedometerGraphicsTasks[5];

void PoketchPedometerGraphics_StartTask(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_TaskIsNotActive(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_NoActiveTasks(PedometerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateButtonSprite(SysTask *task, void *taskMan);

void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);
