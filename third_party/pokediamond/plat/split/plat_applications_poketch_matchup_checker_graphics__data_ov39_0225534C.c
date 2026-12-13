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

const PoketchTask sMatchupCheckerTasks[] = {
    { MATCHUP_CHECKER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { MATCHUP_CHECKER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { MATCHUP_CHECKER_GRAPHICS_PRESS_BUTTON, Task_PressButton, 0 },
    { MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON, Task_ReleaseButton, 0 },
    { MATCHUP_CHECKER_GRAPHICS_UPDATE_LEFT, Task_UpdateLeftMonIcon, 0 },
    { MATCHUP_CHECKER_GRAPHICS_UPDATE_RIGHT, Task_UpdateRightMonIcon, 0 },
    { MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP, Task_RunMatchupAnimation, 0 },
    { 0 }
};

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

void ResetIndicatorPositions(MatchupCheckerGraphics *graphics);

void Task_RunMatchupAnimation(SysTask *task, void *taskMan);

// clang-format off
const int sCommandsIncompatible[] = {
    ANIM_COMMAND_MOVE_FORWARD, 16, 16,
    ANIM_COMMAND_WAIT, 16,
    ANIM_COMMAND_FLIP_LUVDISCS,
    ANIM_COMMAND_PLAY_SOUND, SEQ_SE_DP_POKETCH_013_sseq,
    ANIM_COMMAND_MOVE_BACKWARD, 16, 16,
    ANIM_COMMAND_END
};

extern const int sCommandsLowCompatibility[6];

const int sCommandsMedCompatibility[] = {
    ANIM_COMMAND_MOVE_FORWARD, 16, 16,
    ANIM_COMMAND_PLAY_SOUND, SEQ_SE_DP_POKETCH_012_sseq,
    ANIM_COMMAND_MOVE_FORWARD, 16, 16,
    ANIM_COMMAND_PLAY_SOUND, SEQ_SE_DP_POKETCH_012_sseq,
    ANIM_COMMAND_END
};

extern const int sCommandsMaxCompatibility[31];
// clang-format on

void InitAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);

BOOL RunAnimationSequence(MatchupCheckerGraphics *graphics, const MatchupCheckerData *matchupData);
