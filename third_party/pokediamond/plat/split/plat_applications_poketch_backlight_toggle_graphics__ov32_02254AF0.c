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

BOOL PoketchBacklightToggleGraphics_New(BacklightToggleGraphics **dest, const BacklightData *backlight, BgConfig *bgConfig);

void PoketchBacklightToggleGraphics_Free(BacklightToggleGraphics *graphics);

void SetupSprites(BacklightToggleGraphics *graphics, const BacklightData *backlight);

void UnloadSprites(BacklightToggleGraphics *graphics)
{
    PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->animation);
    PoketchAnimation_FreeSpriteData(&graphics->sprite);
}

extern const PoketchTask sBacklightToggleGraphicsTasks[4];

void PoketchBacklightToggleGraphics_StartTask(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID)
{
    PoketchTask_Start(sBacklightToggleGraphicsTasks, taskID, graphics, graphics->backlight, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchBacklighToggleGraphics_TaskIsNotActive(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchBacklightToggle_NoActiveTasks(BacklightToggleGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    BacklightToggleGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateSwitch(SysTask *task, void *taskMan);
