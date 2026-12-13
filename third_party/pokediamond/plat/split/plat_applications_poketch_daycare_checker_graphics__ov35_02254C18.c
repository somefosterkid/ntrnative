#include "applications/poketch/daycare_checker/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void UnloadSprites(DaycareCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ReloadDaycareState(SysTask *task, void *taskMan);
void Task_UpdateMosaicSize(SysTask *task, void *taskMan);

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics);
void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus);
void DrawSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);
void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);

BOOL PoketchDaycareCheckerGraphics_New(DaycareCheckerGraphics **dest, const DaycareStatus *daycareStatus, BgConfig *bgConfig);

void PoketchDaycareCheckerGraphics_Free(DaycareCheckerGraphics *graphics);

void SetupSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

void UnloadSprites(DaycareCheckerGraphics *graphics)
{
    for (int index = 0; index < NUM_DAYCARE_SPRITES; index++) {
        if (graphics->sprites[index]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprites[index]);
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->monAnimData);
    PoketchAnimation_FreeSpriteData(&graphics->symbolAnimData);
}

extern const PoketchTask daycareTasks[4];

void PoketchDaycareCheckerGraphics_StartTask(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID)
{
    PoketchTask_Start(daycareTasks, taskID, graphics, graphics->dayCareSummary, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchDaycareCheckerGraphics_TaskIsNotActive(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchDaycareCheckerGraphics_NoActiveTasks(DaycareCheckerGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    DaycareCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawAppBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ReloadDaycareState(SysTask *task, void *taskMan);

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics);

void Task_UpdateMosaicSize(SysTask *task, void *taskMan);

void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus);

void DrawSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);

void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);
