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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(ColorChangerGraphics *graphics, const ColorChangerData *colorData);
void UnloadSprites(ColorChangerGraphics *graphics);
void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateColor(SysTask *task, void *taskMan);

BOOL PoketchColorChangerGraphics_New(ColorChangerGraphics **dest, const ColorChangerData *colorData, BgConfig *bgConfig);

void SetupSprites(ColorChangerGraphics *graphics, const ColorChangerData *colorData);

void UnloadSprites(ColorChangerGraphics *graphics)
{
    if (graphics->sprite) {
        PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprite);
    }

    PoketchAnimation_FreeSpriteData(&graphics->spriteData);
}

void PoketchColorChangerGraphics_Free(ColorChangerGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

extern const PoketchTask sColorChangerTasks[4];

void PoketchColorChangerGraphics_StartTask(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID)
{
    PoketchTask_Start(sColorChangerTasks, taskID, graphics, graphics->colorData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchColorChanger_TaskIsNotActive(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchColorChangerGraphics_NoActiveTasks(ColorChangerGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    ColorChangerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateColor(SysTask *task, void *taskMan);
