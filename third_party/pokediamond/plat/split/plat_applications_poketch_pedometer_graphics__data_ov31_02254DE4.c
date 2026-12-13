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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);
void UnloadSprites(PedometerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateButtonSprite(SysTask *task, void *taskMan);
void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);

BOOL PoketchPedometerGraphics_New(PedometerGraphics **dest, const PedometerData *pedometerData, BgConfig *bgConfig);

void PoketchPedometerGraphics_Free(PedometerGraphics *graphics);

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);

void UnloadSprites(PedometerGraphics *graphics);

const PoketchTask sPedometerGraphicsTasks[] = {
    { PEDOMETER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { PEDOMETER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { PEDOMETER_GRAPHICS_UPDATE_BUTTON, Task_UpdateButtonSprite, 0 },
    { PEDOMETER_GRAPHICS_UPDATE_VALUE, Task_UpdateValue, 0 },
    { 0 }
};

void PoketchPedometerGraphics_StartTask(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_TaskIsNotActive(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_NoActiveTasks(PedometerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateButtonSprite(SysTask *task, void *taskMan);

void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);
