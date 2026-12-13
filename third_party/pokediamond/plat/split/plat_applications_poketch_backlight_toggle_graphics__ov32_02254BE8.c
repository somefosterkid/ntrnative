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

extern const PoketchTask sBacklightToggleGraphicsTasks[4];

void PoketchBacklightToggleGraphics_StartTask(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklighToggleGraphics_TaskIsNotActive(BacklightToggleGraphics *graphics, enum BacklightToggleGraphicsTask taskID);

BOOL PoketchBacklightToggle_NoActiveTasks(BacklightToggleGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    BacklightToggleGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    UnloadSprites(graphics);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_UpdateSwitch(SysTask *task, void *taskMan)
{
    BacklightToggleGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const BacklightData *backlight = PoketchTask_GetConstTaskData(taskMan);

    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);

    if (backlight->isOn) {
        PoketchAnimation_UpdateAnimationIdx(graphics->animation, 0);
        PM_SetBackLight(PM_LCD_BOTTOM, PM_BACKLIGHT_ON);
    } else {
        PoketchAnimation_UpdateAnimationIdx(graphics->animation, 1);
        PM_SetBackLight(PM_LCD_BOTTOM, PM_BACKLIGHT_OFF);
    }

    EndTask(taskMan);
}
