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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void Task_UpdateLeftMonIcon(SysTask *task, void *taskMan);

void Task_UpdateRightMonIcon(SysTask *task, void *taskMan);

void UpdateMonIcon(MatchupCheckerGraphics *graphics, u32 spriteIdx, u32 partyIdx, u16 species, u16 form);

void ResetIndicatorPositions(MatchupCheckerGraphics *graphics)
{
    PoketchAnimation_SetSpritePosition(graphics->sprites[SPRITE_LUVDISC_LEFT], FX32_CONST(48), FX32_CONST(88));
    PoketchAnimation_SetSpritePosition(graphics->sprites[SPRITE_LUVDISC_RIGHT], FX32_CONST(176), FX32_CONST(88));
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_LUVDISC_LEFT], 5);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_LUVDISC_RIGHT], 6);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HEART_METER], 0);
}

void Task_RunMatchupAnimation(SysTask *task, void *taskMan)
{
    MatchupCheckerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MatchupCheckerData *matchupData = PoketchTask_GetConstTaskData(taskMan);
    u32 indicatorState = PoketchTask_GetState(taskMan);

    if (indicatorState != 0 && graphics->killIndicatorTask) {
        EndTask(taskMan);
        return;
    }

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->killIndicatorTask = FALSE;
        ResetIndicatorPositions(graphics);
        InitAnimationSequence(graphics, matchupData);
        PoketchTask_IncrementState(taskMan);
        break;
    case 1:
        if (RunAnimationSequence(graphics, matchupData)) {
            EndTask(taskMan);
        }
        break;
    }
}

// clang-format off
extern const int sCommandsIncompatible[12];

extern const int sCommandsLowCompatibility[6];

extern const int sCommandsMedCompatibility[11];

extern const int sCommandsMaxCompatibility[31];
// clang-format on

void InitAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData)
{
    graphics->commandState = 0;
    graphics->commandIdx = 0;
    graphics->luvdiscOffset = 0;
    graphics->commandTimer = 0;

    switch (matchupData->compatibility) {
    case 3:
        graphics->animationCommands = sCommandsIncompatible;
        break;
    case 2:
        graphics->animationCommands = sCommandsLowCompatibility;
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HEART_METER], 1);
        break;
    case 1:
        graphics->animationCommands = sCommandsMedCompatibility;
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HEART_METER], 2);
        break;
    case 0:
        graphics->animationCommands = sCommandsMaxCompatibility;
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HEART_METER], 3);
        break;
    }

    RunAnimationSequence(graphics, matchupData);
}

BOOL RunAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData)
{
func_start:
    switch (graphics->commandState) {
    case 0:
        while (graphics->commandState == 0) {
            switch (graphics->animationCommands[graphics->commandIdx++]) {
            case ANIM_COMMAND_END:
                return TRUE;
            case ANIM_COMMAND_MOVE_FORWARD:
                graphics->commandTimer = graphics->animationCommands[graphics->commandIdx++];
                graphics->offsetStep = graphics->animationCommands[graphics->commandIdx++];
                graphics->offsetStep *= FX32_ONE;
                graphics->commandEndOffset = graphics->luvdiscOffset + graphics->offsetStep;
                graphics->offsetStep /= graphics->commandTimer;
                graphics->commandState = 1;
                break;
            case ANIM_COMMAND_MOVE_BACKWARD:
                graphics->commandTimer = graphics->animationCommands[graphics->commandIdx++];
                graphics->offsetStep = graphics->animationCommands[graphics->commandIdx++];
                graphics->offsetStep *= FX32_ONE;
                graphics->offsetStep *= -1;
                graphics->commandEndOffset = graphics->luvdiscOffset + graphics->offsetStep;
                graphics->offsetStep /= graphics->commandTimer;
                graphics->commandState = 1;
                break;
            case ANIM_COMMAND_WAIT:
                graphics->commandTimer = graphics->animationCommands[graphics->commandIdx++];
                graphics->commandState = 2;
                break;
            case ANIM_COMMAND_PLAY_SOUND:
                PoketchSystem_PlaySoundEffect(graphics->animationCommands[graphics->commandIdx++]);
                break;
            case ANIM_COMMAND_FLIP_LUVDISCS:
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_LUVDISC_LEFT], 6);
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_LUVDISC_RIGHT], 5);
                break;
            case ANIM_COMMAND_UPDATE_SPRITE:
                u32 sprite = graphics->animationCommands[graphics->commandIdx++];
                u32 animIdx = graphics->animationCommands[graphics->commandIdx++];
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[sprite], animIdx);
                break;
            }
        }
        break;
    case 1:
        if (graphics->commandTimer) {
            graphics->commandTimer--;

            if (graphics->commandTimer) {
                graphics->luvdiscOffset += graphics->offsetStep;
            } else {
                graphics->luvdiscOffset = graphics->commandEndOffset;
            }

            PoketchAnimation_SetSpritePosition(graphics->sprites[SPRITE_LUVDISC_LEFT], FX32_CONST(48) + graphics->luvdiscOffset, FX32_CONST(88));
            PoketchAnimation_SetSpritePosition(graphics->sprites[SPRITE_LUVDISC_RIGHT], FX32_CONST(176) - graphics->luvdiscOffset, FX32_CONST(88));
        }

        if (graphics->commandTimer == 0) {
            graphics->commandState = 0;
            goto func_start;
        }
        break;
    case 2:
        if (graphics->commandTimer) {
            graphics->commandTimer--;
        } else {
            graphics->commandState = 0;
            goto func_start;
        }

        break;
    }

    return FALSE;
}
