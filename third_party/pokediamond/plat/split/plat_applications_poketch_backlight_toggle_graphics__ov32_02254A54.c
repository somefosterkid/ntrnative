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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(BacklightToggleGraphics *graphics, const BacklightData *backlight);
void UnloadSprites(BacklightToggleGraphics *graphics);
void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateSwitch(SysTask *task, void *taskMan);

BOOL PoketchBacklightToggleGraphics_New(BacklightToggleGraphics **dest, const BacklightData *backlight, BgConfig *bgConfig)
{
    BacklightToggleGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(BacklightToggleGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, BACKLIGHT_TOGGLE_TASK_SLOTS);
        graphics->backlight = backlight;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        SetupSprites(graphics, backlight);
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchBacklightToggleGraphics_Free(BacklightToggleGraphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

void SetupSprites(BacklightToggleGraphics *graphics, const BacklightData *backlight);

void UnloadSprites(BacklightToggleGraphics *graphics);

extern const PoketchTask sBacklightToggleGraphicsTasks[4];

void PoketchBacklightToggleGraphics_StartTask(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklighToggleGraphics_TaskIsNotActive(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklightToggle_NoActiveTasks(BacklightToggleGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateSwitch(SysTask *task, void *taskMan);
