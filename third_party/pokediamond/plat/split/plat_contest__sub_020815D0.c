#include "contest.h"

#include <nitro.h>
#include <string.h>

#include "constants/accessories.h"
#include "constants/contests.h"
#include "constants/heap.h"
#include "generated/game_records.h"
#include "generated/object_events_gfx.h"
#include "generated/pokemon_contest_ranks.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/contest_camera_flash_task.h"
#include "struct_defs/contest_player_mon_dto.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/struct_02029C88.h"
#include "struct_defs/visual_competition_app_args.h"

#include "field/field_system.h"
#include "overlay006/ov6_022489E4.h"
#include "overlay006/struct_ov6_02248DD8.h"
#include "overlay017/ov17_0223B140.h"
#include "overlay017/ov17_0223CB1C.h"
#include "overlay017/ov17_0223DAD0.h"
#include "overlay017/ov17_0224F4D4.h"
#include "overlay022/ov22_02255D44.h"
#include "pch/global_pch.h"
#include "savedata/save_table.h"

#include "assert.h"
#include "brightness_controller.h"
#include "chatot_cry.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_records.h"
#include "heap.h"
#include "journal.h"
#include "link_contest_records.h"
#include "math_util.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "ribbon.h"
#include "rtc.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "unk_020298BC.h"
#include "unk_020363E8.h"
#include "unk_02094EDC.h"
#include "unk_02095AF0.h"
#include "vars_flags.h"

FS_EXTERN_OVERLAY(overlay17);
FS_EXTERN_OVERLAY(overlay22);

typedef struct ContestTaskEnv {
    Contest *contest;
    int state;
} ContestTaskEnv;

Contest *Contest_New(void);
void Contest_InternalFree(Contest *contest);
void Contest_SetLCRNGSeed(Contest *contest);
u16 Contest_GetRNGNext(Contest *contest);
BOOL Contest_SetUpLinkContest(Contest *contest);
BOOL Contest_IsCommTaskDoneInternal(Contest *contest);
void sub_02093C6C(SysTask *param0, void *param1);
BOOL FieldTask_RunContest(FieldTask *param0);
BOOL FieldTask_RunPracticeCompetition(FieldTask *param0);
void Contest_GetVisualCompetitionAppArgs(Contest *contest);
void Contest_VisualCompetitionAppArgsFree(Contest *contest);
void sub_020944E8(Contest *contest);
void sub_0209451C(SysTask *param0, void *param1);
void sub_02094EB4(Contest *contest, int contestantID, UnkStruct_ov6_02248DD8 *param2);
void SysTask_DoContestCameraFlash(SysTask *sysTask, void *contestParam);
int CalcMonContestFame(Pokemon *mon, enum PokemonContestType contestType);
void sub_020939E0(Contest *contest, int isGameCompleted, int isNatDexObtained);

extern const ApplicationManagerTemplate ActingCompetitionAppTemplate;

extern const ApplicationManagerTemplate DanceCompetitionAppTemplate;

extern const ApplicationManagerTemplate VisualCompetitionScoringAppTemplate;

extern const ApplicationManagerTemplate ContestFinalScoringAppTemplate;

extern const ApplicationManagerTemplate VisualCompetitionAppTemplate;

#define CAMERA_FLASH_FRAME_DELAY_ARRAY_TERMINATOR 0xFF

extern ALIGN_4 const u8 sNormalRankCameraFrameDelays[2][3];

extern ALIGN_4 const u8 sGreatRankCameraFrameDelays[2][4];

extern ALIGN_4 const u8 sUltraRankCameraFrameDelays[2][5];

extern ALIGN_4 const u8 sLinkMasterRankCameraFrameDelays[2][6];

void FieldTask_InitRunContestTask(FieldTask *fieldTask, Contest *contest);

enum ContestManagerState {
    CONTEST_MANAGER_STATE_START,
    CONTEST_MANAGER_STATE_WAIT_FOR_COMM_TASK,
    CONTEST_MANAGER_STATE_START_COMM_SYNC_0,
    CONTEST_MANAGER_STATE_CONFIRM_COMM_SYNC_0,
    CONTEST_MANAGER_STATE_RUN_APP_VISUAL_COMPETITION,
    CONTEST_MANAGER_STATE_5,
    CONTEST_MANAGER_STATE_WAIT_FOR_COMM_TASK_2,
    CONTEST_MANAGER_STATE_RUN_APP_VISUAL_COMPETITION_SCORING,
    CONTEST_MANAGER_STATE_RUN_APP_DANCE_COMPETITION,
    CONTEST_MANAGER_STATE_RUN_APP_ACTING_COMPETITION,
    CONTEST_MANAGER_STATE_RUN_APP_FINAL_SCORING,
    CONTEST_MANAGER_STATE_WAIT_ONE_FRAME,
    CONTEST_MANAGER_STATE_RETURN_TO_MAP,
    CONTEST_MANAGER_STATE_END
};

BOOL FieldTask_RunContest(FieldTask *fieldTask);

BOOL FieldTask_RunPracticeCompetition(FieldTask *fieldTask);

Contest *Contest_New(void);

void Contest_InternalFree(Contest *contest);

Contest *Contest_Init(const PlayerMonContestDTO *playerMonContestDTO);

void sub_020939E0(Contest *contest, int isGameCompleted, int isNatDexObtained);

void Contest_Free(Contest *contest);

int CalcMonContestFame(Pokemon *mon, enum PokemonContestType contestType);

void Contest_GetVisualCompetitionAppArgs(Contest *contest)
{
    VisualCompetitionAppArgs *appArgs;

    sub_0202A25C(contest->unk_00.unk_E8[contest->unk_00.playerContestantID]);

    appArgs = Heap_Alloc(HEAP_ID_20, sizeof(VisualCompetitionAppArgs));
    MI_CpuClear8(appArgs, sizeof(VisualCompetitionAppArgs));

    appArgs->mon = contest->unk_00.contestMons[contest->unk_00.playerContestantID];
    appArgs->unk_04 = contest->unk_00.unk_E8[contest->unk_00.playerContestantID];
    appArgs->unk_08 = contest->unk_00.unk_112;

    if (contest->isLinkContest == TRUE) {
        appArgs->contestRank = CONTEST_RANK_LINK;
    } else {
        appArgs->contestRank = contest->unk_00.contestRank;
    }

    appArgs->competitionType = contest->unk_00.competitionType;
    appArgs->contestType = contest->unk_00.contestType;
    appArgs->fashionCase = ImageClips_GetFashionCase(contest->imageClips);
    appArgs->unk_1C = &contest->unk_1984;
    appArgs->options = contest->options;
    appArgs->trainerInfo = contest->trainerInfo;

    contest->visualCompetitionAppArgs = appArgs;
}

void Contest_VisualCompetitionAppArgsFree(Contest *contest)
{
    Heap_Free(contest->visualCompetitionAppArgs);
    contest->visualCompetitionAppArgs = NULL;
}

void sub_02093C6C(SysTask *sysTask, void *param1);

BOOL Contest_SetUpLinkContest(Contest *contest);

BOOL Contest_IsCommTaskDone(Contest *contest);

BOOL Contest_IsCommTaskDoneInternal(Contest *contest);

void sub_020944E8(Contest *contest);

void sub_0209451C(SysTask *sysTask, void *param1);

void Contest_BufferJudgeName(Contest *contest, int judgeID, StringTemplate *strTemplate, u32 idx);

void Contest_BufferContestantTrainerName(Contest *contest, int contestantEntryNum, StringTemplate *strTemplate, u32 idx);

void Contest_BufferMonNickname(Contest *contest, int contestantEntryNum, StringTemplate *strTemplate, u32 idx);

void Contest_BufferContestRank(Contest *contest, StringTemplate *strTemplate, u32 idx);

void Contest_BufferContestType(Contest *contest, StringTemplate *strTemplate, u32 idx);

void Contest_BufferWinningContestantTrainerName(Contest *contest, StringTemplate *strTemplate, u32 param2);

void Contest_BufferWinningContestantMonName(Contest *contest, StringTemplate *strTemplate, u32 idx);

BOOL Contest_True(Contest *contest);

void Contest_StartCommSync(Contest *contest, u8 syncNo);

BOOL Contest_IsSyncState(Contest *contest, u8 syncState);

int Contest_GetPlayerContestPlacement(Contest *contest);

int Contest_GetWinningContestantEntryNum(Contest *contest);

int Contest_GetPlayerContestantEntryNum(Contest *contest);

int Contest_GetContestantObjEventGFX(Contest *contest, int contestantEntryNum);

int Contest_GetContestantMonContestFame(Contest *contest, int contestantEntryNum);

int Contest_GetContestMode(Contest *contest);

void Contest_GetContestInfo(Contest *contest, u16 *contestRank, u16 *contestType, u16 *competitionType, u16 *monPartySlot);

void Contest_LockAutoScrollForLinkContests(Contest *contest);

void Contest_LockTextSpeed(Contest *contest);

BOOL Contest_CheckPlayerMonHasRibbon(Contest *contest);

void Contest_SetRibbonName(Contest *contest, StringTemplate *string, u32 idx, int unused);

u32 Contest_CalcFirstTimeVictoryAccessoryReward(Contest *contest);

void Contest_StartCameraFlashTask(Contest *contest, int contestantEntryNum);

BOOL Contest_CameraFlashTaskDone(Contest *contest);

void SysTask_DoContestCameraFlash(SysTask *sysTask, void *contestParam);

void sub_02094BB4(Contest *contest, int *destWinningContestantEntryNum, BOOL *destIsLinkContest, int *param3, BOOL *destIsPracticeCompetition, int *param5);

void Contest_EndContest(Contest *contest, SaveData *saveData, u32 mapID, JournalEntry *journalEntry);

void Contest_SetLCRNGSeed(Contest *contest);

u16 Contest_GetRNGNext(Contest *contest);

u16 Contest_GetSeededRNGNext(u32 seed, u32 *destRNGVal);

void sub_02094EB4(Contest *contest, int contestantID, UnkStruct_ov6_02248DD8 *param2);
