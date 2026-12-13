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

void UnloadSprites(BacklightToggleGraphics *graphics);

const PoketchTask sBacklightToggleGraphicsTasks[] = {
    { BACKLIGHT_TOGGLE_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { BACKLIGHT_TOGGLE_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { BACKLIGHT_TOGGLE_GRAPHICS_UPDATE_SWITCH, Task_UpdateSwitch, 0 },
    { 0 }
};

void PoketchBacklightToggleGraphics_StartTask(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklighToggleGraphics_TaskIsNotActive(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklightToggle_NoActiveTasks(BacklightToggleGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateSwitch(SysTask *task, void *taskMan);
