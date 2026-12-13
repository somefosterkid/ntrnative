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

extern const PoketchTask daycareTasks[4];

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

void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level)
{
    u32 digits[3];

    if (level > MAX_POKEMON_LEVEL) {
        level = MAX_POKEMON_LEVEL;
    }

    CP_SetDiv32_32(level, 100);
    digits[0] = CP_GetDivResult32();

    CP_SetDiv32_32(CP_GetDivRemainder32(), 10);
    digits[1] = CP_GetDivResult32();
    digits[2] = CP_GetDivRemainder32();

    for (int index = 0; index < 3; index++) {
        PoketchAnimation_UpdateAnimationIdx(digitSprites[index], digits[index]);
    }

    PoketchAnimation_HideSprite(digitSprites[0], level < 100);
    PoketchAnimation_HideSprite(digitSprites[1], level < 10);
}

void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender)
{
    switch (gender) {
    case GENDER_MALE:
        PoketchAnimation_UpdateAnimationIdx(genderSymbol, 10);
        break;
    case GENDER_FEMALE:
        PoketchAnimation_UpdateAnimationIdx(genderSymbol, 11);
        break;
    default:
        PoketchAnimation_UpdateAnimationIdx(genderSymbol, 12);
        break;
    }
}
