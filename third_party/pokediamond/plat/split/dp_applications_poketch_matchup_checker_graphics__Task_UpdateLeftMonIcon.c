#include "applications/poketch/matchup_checker/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"

#define ANIM_COMMAND_END           -1
#define ANIM_COMMAND_MOVE_FORWARD  -2
#define ANIM_COMMAND_MOVE_BACKWARD -3
#define ANIM_COMMAND_WAIT          -4
#define ANIM_COMMAND_PLAY_SOUND    -5
#define ANIM_COMMAND_FLIP_LUVDISCS -6
#define ANIM_COMMAND_UPDATE_SPRITE -7

void SetupSprites(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);
void UnloadSprites(MatchupCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_PressButton(SysTask *task, void *taskMan);
void Task_ReleaseButton(SysTask *task, void *taskMan);
void Task_UpdateLeftMonIcon(SysTask *task, void *taskMan);
void Task_UpdateRightMonIcon(SysTask *task, void *taskMan);
void Task_RunMatchupAnimation(SysTask *task, void *taskMan);

void UpdateMonIcon(MatchupCheckerGraphics *graphics, u32 spriteIdx, u32 partyIdx, u16 species, u16 form);
void ResetIndicatorPositions(MatchupCheckerGraphics *graphics);
void InitAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);
BOOL RunAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);

BOOL PoketchMatchupCheckerGraphics_New(MatchupCheckerGraphics **dest, const MatchupCheckerData *matchupData, BgConfig *bgConfig);

void PoketchMatchupCheckerGraphics_Free(MatchupCheckerGraphics *graphics);

void SetupSprites(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);

void UnloadSprites(MatchupCheckerGraphics *graphics);

extern const PoketchTask sMatchupCheckerTasks[8];

void PoketchMatchupCheckerGraphics_StartTask(MatchupCheckerGraphics *graphics, enum MatchupCheckerGraphicsTask taskID);

BOOL PoketchMatchupCheckerGraphics_TaskIsNotActive(MatchupCheckerGraphics *graphics, enum MatchupCheckerGraphicsTask taskID);

BOOL PoketchMatchupCheckerGraphics_NoActiveTasks(MatchupCheckerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_PressButton(SysTask *task, void *taskMan);

void Task_ReleaseButton(SysTask *task, void *taskMan);

void Task_UpdateLeftMonIcon(SysTask *task, void *taskMan)
{
    MatchupCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MatchupCheckerData *matchupData = PoketchTask_GetConstTaskData(taskMan);
    int idx = matchupData->leftMonIdx;

    PoketchSystem_PlaySoundEffect(0x663);
    UpdateMonIcon(graphics, SPRITE_MON_ICON_LEFT, idx, matchupData->species[idx], matchupData->forms[idx]);
    ResetIndicatorPositions(graphics);
    EndTask(taskMan);
}

void Task_UpdateRightMonIcon(SysTask *task, void *taskMan)
{
    MatchupCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MatchupCheckerData *matchupData = PoketchTask_GetConstTaskData(taskMan);
    int idx = matchupData->rightMonIdx;

    PoketchSystem_PlaySoundEffect(0x663);
    UpdateMonIcon(graphics, SPRITE_MON_ICON_RIGHT, idx, matchupData->species[idx], matchupData->forms[idx]);
    ResetIndicatorPositions(graphics);
    EndTask(taskMan);
}

void UpdateMonIcon(MatchupCheckerGraphics *graphics, u32 spriteIdx, u32 partyIdx, u16 species, u16 form)
{
    PoketchAnimation_AnimatedSpriteData *sprite = graphics->sprites[spriteIdx];
    u32 animIdx;

    if (spriteIdx == SPRITE_MON_ICON_RIGHT) {
        animIdx = 4;
    } else {
        if (SpeciesData_GetSpeciesValue(species, SPECIES_DATA_FLIP_SPRITE)) {
            animIdx = 4;
        } else {
            animIdx = 5;
        }
    }

    PoketchAnimation_UpdateAnimationIdx(sprite, animIdx);
    PoketchAnimation_SetSpriteCharNo(sprite, graphics->monIconTileOffset + partyIdx * 16);
    PoketchAnimation_SetCParam(sprite, 1 + PokeIconPaletteIndex(species, form, 0));
}

void ResetIndicatorPositions(MatchupCheckerGraphics *graphics);

void Task_RunMatchupAnimation(SysTask *task, void *taskMan);

// clang-format off
extern const int sCommandsIncompatible[12];

extern const int sCommandsLowCompatibility[6];

extern const int sCommandsMedCompatibility[11];

extern const int sCommandsMaxCompatibility[31];
// clang-format on

void InitAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);

BOOL RunAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);
