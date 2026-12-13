#include "applications/poketch/analog_watch/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

static void EndTask(PoketchTaskManager *graphics);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_UpdateTime(SysTask *task, void *taskMan);
static void Task_UpdateBrightness(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_Empty(SysTask *task, void *taskMan);

BOOL SetupSprites(AnalogWatchGraphics *graphics);
static void UpdateClockHandSprites(AnalogWatchGraphics *graphics);
static void UnloadSprites(AnalogWatchGraphics *graphics);

BOOL PoketchAnalogWatch_New(AnalogWatchGraphics **dest, const AnalogWatchData *watchData, BgConfig *bgConfig);

void PoketchAnalogWatchGraphics_Free(AnalogWatchGraphics *graphics);

void Task_Empty(SysTask *task, void *taskMan);

extern const PoketchTask sAnalogWatchTasks[5];

void PoketchAnalogWatchGraphics_StartTask(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_TaskIsNotActive(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_NoActiveTasks(AnalogWatchGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_UpdateTime(SysTask *task, void *taskMan);

void Task_UpdateBrightness(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateClockHandSprites(AnalogWatchGraphics *graphics);

BOOL SetupSprites(AnalogWatchGraphics *graphics)
{
    static const PoketchAnimation_AnimationData animData[] = {
        {
            .translation = { FX32_CONST(116), FX32_CONST(100) },
            .animIdx = 60,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = TRUE,
        },
        {
            .translation = { FX32_CONST(116), FX32_CONST(100) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = TRUE,
        },
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, analog_watch_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    if (PoketchAnimation_LoadSpriteFromNARC(&graphics->clockHandSprites, NARC_INDEX_GRAPHIC__POKETCH, analog_watch_cell_NCER_lz, analog_watch_anim_NANR_lz, HEAP_ID_POKETCH_APP)) {

        for (int i = 0; i < NUM_SPRITES; i++) {
            graphics->animSpriteData[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->clockHandSprites);
        }

        return TRUE;
    }

    return FALSE;
}

void UnloadSprites(AnalogWatchGraphics *graphics);
