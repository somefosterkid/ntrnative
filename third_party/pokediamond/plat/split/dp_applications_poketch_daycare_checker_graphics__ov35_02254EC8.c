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

void ov35_02254B54(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void UnloadSprites(DaycareCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ReloadDaycareState(SysTask *task, void *taskMan);
void Task_UpdateMosaicSize(SysTask *task, void *taskMan);

void TriggerMosaicUpdate(DaycareCheckerGraphics *graphics);
void LoadDaycareMonIcons(u32 offset, const DaycareStatus *daycareStatus);
void ov35_02254EC8(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);
void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);
void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);

BOOL PoketchDaycareCheckerGraphics_New(DaycareCheckerGraphics **dest, const DaycareStatus *daycareStatus, BgConfig *bgConfig);

void PoketchDaycareCheckerGraphics_Free(DaycareCheckerGraphics *graphics);

void ov35_02254B54(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus);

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

void ov35_02254EC8(DaycareCheckerGraphics *graphics, const DaycareStatus *daycareStatus)
{
    BOOL hideSprite;

    for (int index = 0; index < daycareStatus->numMons; index++) {
        PoketchAnimation_SetCParam(graphics->sprites[index], 1 + PokeIconPaletteIndex(daycareStatus->species[index], daycareStatus->forms[index], FALSE));
    }

    PoketchAnimation_SetCParam(graphics->sprites[2], 1 + PokeIconPaletteIndex(1, 0, TRUE));

    if (daycareStatus->numMons > 0) {
        if (SpeciesData_GetSpeciesValue(daycareStatus->species[0], SPECIES_DATA_FLIP_SPRITE)) {
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[0], 6);
        } else {
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[0], 7);
        }
    }

    SetLevelSprites(&(graphics->sprites[3]), daycareStatus->levels[0]);
    SetLevelSprites(&(graphics->sprites[6]), daycareStatus->levels[1]);
    SetGenderSprites(graphics->sprites[9], daycareStatus->genders[0]);
    SetGenderSprites(graphics->sprites[10], daycareStatus->genders[1]);

    hideSprite = (daycareStatus->numMons == 0);

    PoketchAnimation_HideSprite(graphics->sprites[0], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[3], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[4], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[5], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[9], hideSprite);

    hideSprite = (daycareStatus->numMons <= 1);

    PoketchAnimation_HideSprite(graphics->sprites[1], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[6], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[7], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[8], hideSprite);
    PoketchAnimation_HideSprite(graphics->sprites[10], hideSprite);

    PoketchAnimation_HideSprite(graphics->sprites[2], !daycareStatus->hasEgg);
}

void SetLevelSprites(PoketchAnimation_AnimatedSpriteData **digitSprites, u32 level);

void SetGenderSprites(PoketchAnimation_AnimatedSpriteData *genderSymbol, enum Gender gender);
