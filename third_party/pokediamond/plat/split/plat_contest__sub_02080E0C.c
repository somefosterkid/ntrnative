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

void FieldTask_InitRunContestTask(FieldTask *fieldTask, Contest *contest)
{
    ContestTaskEnv *taskEnv = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(ContestTaskEnv));

    MI_CpuClear8(taskEnv, sizeof(ContestTaskEnv));
    taskEnv->contest = contest;

    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_UNK0:
    case CONTEST_COMPETITION_UNK1:
    case CONTEST_COMPETITION_LINK_OR_OFFICIAL:
        FieldTask_InitCall(fieldTask, FieldTask_RunContest, taskEnv);
        break;
    default:
        FieldTask_InitCall(fieldTask, FieldTask_RunPracticeCompetition, taskEnv);
        break;
    }
}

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

BOOL FieldTask_RunContest(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    ContestTaskEnv *taskEnv = FieldTask_GetEnv(fieldTask);

    switch (taskEnv->state) {
    case CONTEST_MANAGER_STATE_START:
        FieldTransition_FinishMap(fieldTask);
        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_WAIT_FOR_COMM_TASK:
        if (taskEnv->contest->isLinkContest == FALSE || Contest_IsCommTaskDoneInternal(taskEnv->contest) == 1) {
            taskEnv->state++;
        }
        break;
    case CONTEST_MANAGER_STATE_START_COMM_SYNC_0:
        if (taskEnv->contest->isLinkContest == TRUE) {
            CommTiming_StartSync(0);
        }

        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_CONFIRM_COMM_SYNC_0:
        if (taskEnv->contest->isLinkContest == TRUE) {
            if (CommTiming_IsSyncState(0) == TRUE) {
                taskEnv->state++;
            }
        } else {
            taskEnv->state++;
        }
        break;
    case CONTEST_MANAGER_STATE_RUN_APP_VISUAL_COMPETITION:
        Contest_GetVisualCompetitionAppArgs(taskEnv->contest);
        FieldTask_RunApplication(fieldTask, &VisualCompetitionAppTemplate, taskEnv->contest->visualCompetitionAppArgs);
        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_5:
        Contest_VisualCompetitionAppArgsFree(taskEnv->contest);

        if (taskEnv->contest->isLinkContest == TRUE) {
            sub_020944E8(taskEnv->contest);
            taskEnv->state++;
        } else {
            taskEnv->state = CONTEST_MANAGER_STATE_WAIT_FOR_COMM_TASK_2;
        }
        break;
    case CONTEST_MANAGER_STATE_WAIT_FOR_COMM_TASK_2:
        if (taskEnv->contest->isLinkContest == FALSE || Contest_IsCommTaskDoneInternal(taskEnv->contest) == TRUE) {
            taskEnv->state++;
        }
        break;
    case CONTEST_MANAGER_STATE_RUN_APP_VISUAL_COMPETITION_SCORING:
        FieldTask_RunApplication(fieldTask, &VisualCompetitionScoringAppTemplate, taskEnv->contest);
        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_RUN_APP_DANCE_COMPETITION:
        if (taskEnv->contest->unk_00.competitionType == CONTEST_COMPETITION_UNK1 || taskEnv->contest->unk_00.competitionType == CONTEST_COMPETITION_LINK_OR_OFFICIAL) {
            FieldTask_RunApplication(fieldTask, &DanceCompetitionAppTemplate, taskEnv->contest);
        }

        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_RUN_APP_ACTING_COMPETITION:
        if (taskEnv->contest->unk_00.competitionType == CONTEST_COMPETITION_UNK0 || taskEnv->contest->unk_00.competitionType == CONTEST_COMPETITION_LINK_OR_OFFICIAL) {
            FieldTask_RunApplication(fieldTask, &ActingCompetitionAppTemplate, taskEnv->contest);
        }

        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_RUN_APP_FINAL_SCORING:
        FieldTask_RunApplication(fieldTask, &ContestFinalScoringAppTemplate, taskEnv->contest);
        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_WAIT_ONE_FRAME:
        taskEnv->state++;
        break;
    case CONTEST_MANAGER_STATE_RETURN_TO_MAP:
        FieldTransition_StartMap(fieldTask);
        taskEnv->state++;
        break;
    default:
        GF_ASSERT(FALSE);
    case CONTEST_MANAGER_STATE_END:
        Heap_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

BOOL FieldTask_RunPracticeCompetition(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    ContestTaskEnv *taskEnv = FieldTask_GetEnv(fieldTask);

    switch (taskEnv->state) {
    case 0:
        FieldTransition_FinishMap(fieldTask);
        taskEnv->state++;
        break;
    case 1:
        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_VISUAL:
        case CONTEST_COMPETITION_VISUAL:
            Contest_GetVisualCompetitionAppArgs(taskEnv->contest);
            FieldTask_RunApplication(fieldTask, &VisualCompetitionAppTemplate, taskEnv->contest->visualCompetitionAppArgs);
            break;
        }

        taskEnv->state++;
        break;
    case 2:
        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_VISUAL:
        case CONTEST_COMPETITION_VISUAL:
            Contest_VisualCompetitionAppArgsFree(taskEnv->contest);
            break;
        }

        taskEnv->state++;
        break;
    case 3:
        taskEnv->state++;
        break;
    case 4:
        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_VISUAL:
        case CONTEST_COMPETITION_VISUAL:
            FieldTask_RunApplication(fieldTask, &VisualCompetitionScoringAppTemplate, taskEnv->contest);
            break;
        }

        taskEnv->state++;
        break;
    case 5:
        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_DANCE:
        case CONTEST_COMPETITION_DANCE:
            sub_02095338(taskEnv->contest);
            FieldTask_RunApplication(fieldTask, &DanceCompetitionAppTemplate, taskEnv->contest);
            break;
        }

        taskEnv->state++;
        break;
    case 6:
        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_ACTING:
        case CONTEST_COMPETITION_ACTING:
            FieldTask_RunApplication(fieldTask, &ActingCompetitionAppTemplate, taskEnv->contest);
            break;
        }

        taskEnv->state++;
        break;
    case 7: {
        s32 v2[4];
        int v3, v4;

        switch (taskEnv->contest->unk_00.competitionType) {
        case CONTEST_COMPETITION_PRACTICE_VISUAL:
        case CONTEST_COMPETITION_VISUAL:
            for (v3 = 0; v3 < 4; v3++) {
                v2[v3] = sub_02095928(taskEnv->contest, v3)
                    + sub_0209598C(taskEnv->contest, v3);
            }
            break;
        case CONTEST_COMPETITION_PRACTICE_DANCE:
        case CONTEST_COMPETITION_DANCE:
            for (v3 = 0; v3 < 4; v3++) {
                v2[v3] = taskEnv->contest->unk_00.unk_118[v3].unk_04;
            }
            break;
        case CONTEST_COMPETITION_PRACTICE_ACTING:
        case CONTEST_COMPETITION_ACTING:
            for (v3 = 0; v3 < 4; v3++) {
                v2[v3] = taskEnv->contest->unk_00.unk_118[v3].unk_06;
            }
            break;
        }

        v4 = 0;

        for (v3 = 1; v3 < 4; v3++) {
            if (v2[0] < v2[v3]) {
                v4++;
            }
        }

        taskEnv->contest->unk_00.unk_118[0].contestPlacement = v4;
    }
        taskEnv->state++;
        break;
    case 8:
        FieldTransition_StartMap(fieldTask);
        taskEnv->state++;
        break;
    default:
        GF_ASSERT(FALSE);
    case 9:
        Heap_Free(taskEnv);
        return 1;
    }

    return 0;
}

Contest *Contest_New(void)
{
    Contest *contest = Heap_Alloc(HEAP_ID_20, sizeof(Contest));
    MI_CpuClear8(contest, sizeof(Contest));

    contest->unk_00.playerContestantID = PLAYER_CONTESTANT_ID;
    contest->unk_00.connectionCount = 1;
    contest->unk_00.npcCount = CONTEST_NUM_PARTICIPANTS - 1;

    return contest;
}

void Contest_InternalFree(Contest *contest)
{
    Heap_Free(contest);
}

Contest *Contest_Init(const PlayerMonContestDTO *playerMonContestDTO)
{
    Heap_Create(HEAP_ID_FIELD2, HEAP_ID_20, 0x3000 + 0x1000);

    Contest *contest = Contest_New();
    contest->rngSeed = CommPlayerMan_Get();

    Contest_SetLCRNGSeed(contest);

    contest->unk_00.contestType = playerMonContestDTO->contestType;
    contest->unk_00.contestRank = playerMonContestDTO->contestRank;
    contest->unk_00.competitionType = playerMonContestDTO->competitionType;
    contest->unk_00.unk_112 = sub_02083454(playerMonContestDTO->contestRank, FALSE);
    contest->unk_00.unk_10C = contest->unk_00.playerContestantID;
    contest->unk_00.unk_115 = 100;
    contest->unk_00.unk_10D = contest->unk_00.unk_115;
    contest->unk_00.unk_10E = 1;
    contest->imageClips = playerMonContestDTO->imageClips;
    contest->options = playerMonContestDTO->options;
    contest->saveData = playerMonContestDTO->saveData;
    contest->playerMon = playerMonContestDTO->mon;
    contest->monPartySlot = playerMonContestDTO->monPartySlot;
    contest->trainerInfo = playerMonContestDTO->trainerInfo;
    contest->isGameCompleted = playerMonContestDTO->isGameCompleted;
    contest->isNatDexObtained = playerMonContestDTO->isNatDexObtained;

    int i;
    for (i = 0; i < 4; i++) {
        contest->unk_00.unk_E8[i] = sub_02029C88(HEAP_ID_20);
    }

    sub_02082ED0(contest, HEAP_ID_FIELD2, contest->unk_00.unk_10E, contest->unk_00.contestType, contest->unk_00.contestRank);
    contest->party = Party_New(HEAP_ID_20);

    for (i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->unk_00.contestMons[i] = Pokemon_New(HEAP_ID_20);
    }

    for (i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->chatotCry[i] = ChatotCry_New(HEAP_ID_20);
    }

    ChatotCry_Copy(contest->chatotCry[PLAYER_CONTESTANT_ID], playerMonContestDTO->chatotCry);

    {
        Pokemon_Copy(playerMonContestDTO->mon, contest->unk_00.contestMons[PLAYER_CONTESTANT_ID]);
        contest->unk_00.trainerNames[PLAYER_CONTESTANT_ID] = String_Init(8, HEAP_ID_20);
        String_Copy(contest->unk_00.trainerNames[PLAYER_CONTESTANT_ID], playerMonContestDTO->trainerName);

        contest->unk_00.trainerGenders[PLAYER_CONTESTANT_ID] = TrainerInfo_Gender(playerMonContestDTO->trainerInfo);
        contest->unk_00.unk_FC[PLAYER_CONTESTANT_ID] = 0;
        contest->unk_00.monContestFame[PLAYER_CONTESTANT_ID] = CalcMonContestFame(contest->unk_00.contestMons[PLAYER_CONTESTANT_ID], contest->unk_00.contestType);

        if (Contest_IsPracticeCompetition(contest) == FALSE) {
            if (TrainerInfo_Gender(playerMonContestDTO->trainerInfo) == GENDER_MALE) {
                contest->unk_00.contestantObjEventGFX[PLAYER_CONTESTANT_ID] = OBJ_EVENT_GFX_PLAYER_M_CONTEST;
            } else {
                contest->unk_00.contestantObjEventGFX[PLAYER_CONTESTANT_ID] = OBJ_EVENT_GFX_PLAYER_F_CONTEST;
            }
        } else {
            if (TrainerInfo_Gender(playerMonContestDTO->trainerInfo) == GENDER_MALE) {
                contest->unk_00.contestantObjEventGFX[PLAYER_CONTESTANT_ID] = OBJ_EVENT_GFX_PLAYER_M;
            } else {
                contest->unk_00.contestantObjEventGFX[PLAYER_CONTESTANT_ID] = OBJ_EVENT_GFX_PLAYER_F;
            }
        }
    }

    sub_020939E0(contest, playerMonContestDTO->isGameCompleted, playerMonContestDTO->isNatDexObtained);

    if (Contest_IsPracticeCompetition(contest) == TRUE) {
        for (i = 0; i < 4; i++) {
            contest->unk_156[i] = 4 - i - 1;
        }
    } else {
        for (i = 0; i < 4; i++) {
            contest->unk_156[i] = i;
        }
    }

    return contest;
}

void sub_020939E0(Contest *contest, int isGameCompleted, int isNatDexObtained)
{
    int v0 = 4 - 1;
    int i;

    sub_020828E4(contest, HEAP_ID_FIELD2, v0, contest->unk_00.contestType, contest->unk_00.contestRank, contest->unk_00.competitionType, isGameCompleted, isNatDexObtained);

    // starts at 1, because 0 was already initialized for player
    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        sub_02082D60(&contest->unk_00.unk_10[i], contest->unk_00.contestMons[i], HEAP_ID_20);
    }

    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        if (contest->unk_00.trainerNames[i] == NULL) {
            contest->unk_00.trainerNames[i] = String_Init(8, HEAP_ID_20);
        }

        Pokemon_GetValue(contest->unk_00.contestMons[i], 0x90, contest->unk_00.trainerNames[i]);
    }

    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->unk_00.trainerGenders[i] = contest->unk_00.unk_10[i].unk_20_12;
    }

    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->unk_00.unk_FC[i] = contest->unk_00.unk_10[i].unk_20_14;
    }

    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->unk_00.monContestFame[i] = contest->unk_00.unk_10[i].unk_2E;
    }

    for (i = 1; i < CONTEST_NUM_PARTICIPANTS; i++) {
        contest->unk_00.contestantObjEventGFX[i] = contest->unk_00.unk_10[i].unk_08;
    }

    sub_02082B90(contest, HEAP_ID_FIELD2);
}

void Contest_Free(Contest *contest)
{
    Heap_Free(contest->party);

    for (int i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        Heap_Free(contest->unk_00.contestMons[i]);
        String_Free(contest->unk_00.trainerNames[i]);
        Heap_Free(contest->unk_00.unk_E8[i]);
        Heap_Free(contest->chatotCry[i]);
    }

    LCRNG_SetSeed(contest->rngSeed);
    Contest_InternalFree(contest);
    Heap_Destroy(HEAP_ID_20);
}

int CalcMonContestFame(Pokemon *mon, enum PokemonContestType contestType);

void Contest_GetVisualCompetitionAppArgs(Contest *contest);

void Contest_VisualCompetitionAppArgsFree(Contest *contest);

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
