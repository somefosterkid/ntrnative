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

static Contest *Contest_New(void);
static void Contest_InternalFree(Contest *contest);
static void Contest_SetLCRNGSeed(Contest *contest);
u16 Contest_GetRNGNext(Contest *contest);
BOOL Contest_SetUpLinkContest(Contest *contest);
static BOOL Contest_IsCommTaskDoneInternal(Contest *contest);
void sub_02093C6C(SysTask *param0, void *param1);
static BOOL FieldTask_RunContest(FieldTask *param0);
static BOOL FieldTask_RunPracticeCompetition(FieldTask *param0);
void Contest_GetVisualCompetitionAppArgs(Contest *contest);
void Contest_VisualCompetitionAppArgsFree(Contest *contest);
static void sub_020944E8(Contest *contest);
static void sub_0209451C(SysTask *param0, void *param1);
void sub_02094EB4(Contest *contest, int contestantID, UnkStruct_ov6_02248DD8 *param2);
static void SysTask_DoContestCameraFlash(SysTask *sysTask, void *contestParam);
static int CalcMonContestFame(Pokemon *mon, enum PokemonContestType contestType);
static void sub_020939E0(Contest *contest, int isGameCompleted, int isNatDexObtained);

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

void Contest_GetVisualCompetitionAppArgs(Contest *contest);

void Contest_VisualCompetitionAppArgsFree(Contest *contest);

void sub_02093C6C(SysTask *sysTask, void *param1)
{
    Contest *contest = param1;

    switch (contest->linkState) {
    case 0:
        CommTiming_StartSync(5);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 1:
        if (CommTiming_IsSyncState(5) == 1) {
            contest->linkState++;
        }
        break;
    case 2:
        if (sub_02083630(contest) == 1) {
            contest->linkState++;
        }
        break;
    case 3:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 4:
        CommTiming_StartSync(6);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 5:
        if (CommTiming_IsSyncState(6) == 1) {
            contest->linkState++;
        }
        break;
    case 6:
        if (sub_020836BC(contest, contest->unk_00.playerContestantID, contest->unk_00.contestMons[PLAYER_CONTESTANT_ID]) == 1) {
            contest->linkState++;
        }
        break;
    case 7:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 8:
        CommTiming_StartSync(7);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 9:
        if (CommTiming_IsSyncState(7) == 1) {
            contest->linkState++;
        }
        break;
    case 10:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            if (sub_0208373C(contest, contest->unk_00.contestMons) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 11:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 12:
        CommTiming_StartSync(8);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 13:
        if (CommTiming_IsSyncState(8) == 1) {
            contest->linkState++;
        }
        break;
    case 14:
        if (sub_020837B4(contest, contest->unk_00.playerContestantID, &contest->unk_00.unk_10[0]) == 1) {
            contest->linkState++;
        }
        break;
    case 15:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 16:
        CommTiming_StartSync(9);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 17:
        if (CommTiming_IsSyncState(9) == 1) {
            contest->linkState++;
        }
        break;
    case 18:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            if (sub_020837B4(contest, contest->unk_15C, &contest->unk_00.unk_10[contest->unk_15C]) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 19:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->unk_15C++;

            if (contest->unk_15C < 4) {
                contest->linkState--;
            } else {
                contest->unk_15C = 0;
                contest->linkState++;
            }
        }
        break;
    case 20:
        CommTiming_StartSync(10);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 21:
        if (CommTiming_IsSyncState(10) == 1) {
            contest->linkState++;
        }
        break;
    case 22:
        if (sub_020838B4(contest, contest->unk_00.playerContestantID, contest->unk_00.trainerNames[PLAYER_CONTESTANT_ID]) == 1) {
            contest->linkState++;
        }
        break;
    case 23:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            {
                int netID;
                const TrainerInfo *v2;

                for (netID = 0; netID < contest->unk_00.connectionCount; netID++) {
                    v2 = CommInfo_TrainerInfo(netID);
                    String_Clear(contest->unk_00.trainerNames[netID]);
                    TrainerInfo_NameString(v2, contest->unk_00.trainerNames[netID]);
                }
            }

            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 24:
        CommTiming_StartSync(11);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 25:
        if (CommTiming_IsSyncState(11) == 1) {
            contest->linkState++;
        }
        break;
    case 26:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            if (sub_020838B4(contest, contest->unk_15C, contest->unk_00.trainerNames[contest->unk_15C]) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 27:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->unk_15C++;

            if (contest->unk_15C < 4) {
                contest->linkState--;
            } else {
                contest->unk_15C = 0;
                contest->linkState++;
            }
        }
        break;
    case 28:
        MI_CpuCopy8(contest->chatotCry[PLAYER_CONTESTANT_ID], contest->unk_569, ChatotCry_SaveSize());
        CommTiming_StartSync(12);

        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 29:
        if (CommTiming_IsSyncState(12) == 1) {
            contest->linkState++;
        }
        break;
    case 30:
        if (sub_02083AD4(contest, contest->unk_00.playerContestantID, NULL) == 1) {
            contest->linkState++;
        }
        break;
    case 31:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 32:
        CommTiming_StartSync(13);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 33:
        if (CommTiming_IsSyncState(13) == 1) {
            contest->linkState++;
        }
        break;
    case 34:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            if (sub_02083AD4(contest, contest->unk_15C, contest->chatotCry[contest->unk_15C]) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 35:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->unk_15C++;

            if (contest->unk_15C < 4) {
                contest->linkState--;
            } else {
                contest->unk_15C = 0;
                contest->linkState++;
            }
        }
        break;
    case 36:
        CommTiming_StartSync(14);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 37:
        if (CommTiming_IsSyncState(14) == 1) {
            contest->linkState++;
        }
        break;
    case 38: {
        UnkStruct_ov6_02248DD8 v3;

        sub_02094EB4(contest, 0, &v3);

        if (sub_02083B48(contest, contest->unk_00.playerContestantID, &v3) == 1) {
            contest->linkState++;
        }
    } break;
    case 39:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    case 40:
        CommTiming_StartSync(15);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 41:
        if (CommTiming_IsSyncState(15) == 1) {
            contest->linkState++;
        }
        break;
    case 42:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            UnkStruct_ov6_02248DD8 v4;

            sub_02094EB4(contest, contest->unk_15C, &v4);

            if (sub_02083B48(contest, contest->unk_15C, &v4) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 43:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->unk_15C++;

            if (contest->unk_15C < 4) {
                contest->linkState--;
            } else {
                contest->unk_15C = 0;
                contest->linkState++;
            }
        }
        break;
    case 44:
        CommTiming_StartSync(16);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 45:
        if (CommTiming_IsSyncState(16) == 1) {
            contest->linkState++;
        }
        break;
    case 46:
        if (sub_02083834(contest, contest->unk_00.playerContestantID, contest->unk_00.unk_C0) == 1) {
            contest->linkState++;
        }
        break;
    case 47:
        if (contest->unk_568 >= contest->unk_00.connectionCount) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    default: {
        int contestantID;
        const TrainerInfo *trainerInfo;

        for (contestantID = 0; contestantID < contest->unk_00.connectionCount; contestantID++) {
            trainerInfo = CommInfo_TrainerInfo(contestantID);
            contest->unk_00.trainerGenders[contestantID] = TrainerInfo_Gender(trainerInfo);
        }

        for (; contestantID < CONTEST_NUM_PARTICIPANTS; contestantID++) {
            contest->unk_00.trainerGenders[contestantID] = contest->unk_00.unk_10[contestantID].unk_20_12;
        }
    }

        contest->unk_1984.unk_14 = contest->unk_00.unk_10C;
        contest->unk_1984.unk_15 = contest->unk_00.unk_114;
        contest->unk_1984.unk_16 = 1;
        contest->unk_1984.unk_17 = contest->unk_00.connectionCount;

        contest->commTask = NULL;
        contest->linkState = 0;

        SysTask_Done(sysTask);
        return;
    }
}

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
