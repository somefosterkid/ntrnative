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

void UnloadSprites(ColorChangerGraphics *graphics);

void PoketchColorChangerGraphics_Free(ColorChangerGraphics *graphics);

const PoketchTask sColorChangerTasks[] = {
    { COLOR_CHANGER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { COLOR_CHANGER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { COLOR_CHANGER_GRAPHICS_UPDATE_COLOR, Task_UpdateColor, 0 },
    { 0 }
};

void PoketchColorChangerGraphics_StartTask(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID);

BOOL PoketchColorChanger_TaskIsNotActive(ColorChangerGraphics *graphics, enum ColorChangerGraphicsTask taskID);

BOOL PoketchColorChangerGraphics_NoActiveTasks(ColorChangerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateColor(SysTask *task, void *taskMan);
