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

void UnloadSprites(DaycareCheckerGraphics *graphics);

const PoketchTask daycareTasks[] = {
    { DAYCARE_CHECKER_GRAPHICS_INIT, Task_DrawAppBackground, 0 },
    { DAYCARE_CHECKER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { DAYCARE_CHECKER_GRAPHICS_RELOAD, Task_ReloadDaycareState, 0 },
    { 0 }
};

void PoketchDaycareCheckerGraphics_StartTask(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

BOOL PoketchDaycareCheckerGraphics_TaskIsNotActive(DaycareCheckerGraphics *graphics, enum DaycareGraphicsTask taskID);

BOOL PoketchDaycareCheckerGraphics_NoActiveTasks(DaycareCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawAppBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ReloadDaycareState(SysTask *task, void *taskMan);

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics);

void Task_UpdateMosaicSize(SysTask *task, void *taskMan);

void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus);

void DrawSprites(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);

void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);
