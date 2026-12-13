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

void Contest_GetVisualCompetitionAppArgs(Contest *contest);

void Contest_VisualCompetitionAppArgsFree(Contest *contest);

void sub_02093C6C(SysTask *sysTask, void *param1);

BOOL Contest_SetUpLinkContest(Contest *contest);

BOOL Contest_IsCommTaskDone(Contest *contest)
{
    return Contest_IsCommTaskDoneInternal(contest);
}

BOOL Contest_IsCommTaskDoneInternal(Contest *contest)
{
    if (contest->commTask == NULL) {
        return TRUE;
    }

    return FALSE;
}

void sub_020944E8(Contest *contest)
{
    GF_ASSERT(contest->commTask == NULL);

    contest->linkState = 0;
    contest->commTask = SysTask_Start(sub_0209451C, contest, 10);
}

void sub_0209451C(SysTask *sysTask, void *param1)
{
    Contest *contest = param1;

    switch (contest->linkState) {
    case 0:
        CommTiming_StartSync(17);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 1:
        if (CommTiming_IsSyncState(17) == 1) {
            contest->linkState++;
        }
        break;
    case 2:
        if (sub_02095B5C(contest, contest->unk_00.playerContestantID, contest->unk_00.unk_E8[contest->unk_00.playerContestantID]) == 1) {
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
        CommTiming_StartSync(18);
        contest->unk_568 = 0;
        contest->linkState++;
        break;
    case 5:
        if (CommTiming_IsSyncState(18) == 1) {
            contest->linkState++;
        }
        break;
    case 6:
        if (contest->unk_00.playerContestantID == contest->unk_00.unk_10C) {
            if (sub_02095BEC(contest, contest->unk_00.unk_E8) == 1) {
                contest->linkState++;
            }
        } else {
            contest->linkState++;
        }
        break;
    case 7:
        if (contest->unk_568 > 0) {
            contest->unk_568 = 0;
            contest->linkState++;
        }
        break;
    default:
        contest->commTask = NULL;
        contest->linkState = 0;
        SysTask_Done(sysTask);
        return;
    }
}

void Contest_BufferJudgeName(Contest *contest, int judgeID, StringTemplate *strTemplate, u32 idx)
{
    StringTemplate_SetContestJudgeName(strTemplate, idx, contest->unk_00.unk_C0[judgeID].judgeNameMessageID);
}

void Contest_BufferContestantTrainerName(Contest *contest, int contestantEntryNum, StringTemplate *strTemplate, u32 idx)
{
    int contestantID = Contest_ContestantEntryNumToContestantID(contestantEntryNum);
    StringTemplate_SetString(strTemplate, idx, contest->unk_00.trainerNames[contestantID], contest->unk_00.trainerGenders[contestantID], 1, GAME_LANGUAGE);
}

void Contest_BufferMonNickname(Contest *contest, int contestantEntryNum, StringTemplate *strTemplate, u32 idx)
{
    BoxPokemon *boxMon;
    int contestantID = Contest_ContestantEntryNumToContestantID(contestantEntryNum);
    boxMon = Pokemon_GetBoxPokemon(contest->unk_00.contestMons[contestantID]);

    StringTemplate_SetNickname(strTemplate, idx, boxMon);
}

void Contest_BufferContestRank(Contest *contest, StringTemplate *strTemplate, u32 idx)
{
    u32 contestRankMessageID = Contest_GetContestRankTitleMessageID(contest->unk_00.contestRank, contest->unk_00.competitionType, contest->isLinkContest);
    StringTemplate_SetContestRankName(strTemplate, idx, contestRankMessageID);
}

void Contest_BufferContestType(Contest *contest, StringTemplate *strTemplate, u32 idx)
{
    u32 contestTypeMessageID = Contest_GetFullContestTypeMessageID(contest->unk_00.contestType, contest->unk_00.competitionType);
    StringTemplate_SetContestTypeName(strTemplate, idx, contestTypeMessageID);
}

void Contest_BufferWinningContestantTrainerName(Contest *contest, StringTemplate *strTemplate, u32 param2)
{
    int i;

    for (i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        if (contest->unk_00.unk_118[i].contestPlacement == 0) {
            break;
        }
    }

    int contestantID = i;
    int contestantEntryNum = Contest_ContestantIDToContestantEntryNum(contestantID);

    Contest_BufferContestantTrainerName(contest, contestantEntryNum, strTemplate, param2);
}

void Contest_BufferWinningContestantMonName(Contest *contest, StringTemplate *strTemplate, u32 idx)
{
    int contestantID, contestantEntryNum;
    int i;

    for (i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        if (contest->unk_00.unk_118[i].contestPlacement == 0) {
            break;
        }
    }

    contestantID = i;
    contestantEntryNum = Contest_ContestantIDToContestantEntryNum(contestantID);

    Contest_BufferMonNickname(contest, contestantEntryNum, strTemplate, idx);
}

BOOL Contest_True(Contest *contest)
{
    return TRUE;
}

void Contest_StartCommSync(Contest *contest, u8 syncNo)
{
    if (contest->isLinkContest == FALSE) {
        return;
    }

    CommTiming_StartSync(syncNo);
}

BOOL Contest_IsSyncState(Contest *contest, u8 syncState)
{
    if (contest->isLinkContest == FALSE) {
        return TRUE;
    }

    if (CommTiming_IsSyncState(syncState) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

int Contest_GetPlayerContestPlacement(Contest *contest)
{
    return contest->unk_00.unk_118[contest->unk_00.playerContestantID].contestPlacement;
}

int Contest_GetWinningContestantEntryNum(Contest *contest)
{
    int contestantID;

    for (contestantID = 0; contestantID < CONTEST_NUM_PARTICIPANTS; contestantID++) {
        if (contest->unk_00.unk_118[contestantID].contestPlacement == 0) {
            return Contest_ContestantIDToContestantEntryNum(contestantID);
        }
    }

    return 0;
}

int Contest_GetPlayerContestantEntryNum(Contest *contest)
{
    return Contest_ContestantIDToContestantEntryNum(contest->unk_00.playerContestantID);
}

int Contest_GetContestantObjEventGFX(Contest *contest, int contestantEntryNum)
{
    int contestantID = Contest_ContestantEntryNumToContestantID(contestantEntryNum);
    int contestantObjEventGFX = contest->unk_00.contestantObjEventGFX[contestantID];

    return contestantObjEventGFX;
}

int Contest_GetContestantMonContestFame(Contest *contest, int contestantEntryNum)
{
    int ContestantID = Contest_ContestantEntryNumToContestantID(contestantEntryNum);
    return contest->unk_00.monContestFame[ContestantID];
}

int Contest_GetContestMode(Contest *contest)
{
    if (contest->isLinkContest == TRUE) {
        return CONTEST_MODE_LINK;
    }

    if (Contest_IsPracticeCompetition(contest) == TRUE) {
        return CONTEST_MODE_PRACTICE;
    }

    return CONTEST_MODE_OFFICIAL;
}

void Contest_GetContestInfo(Contest *contest, u16 *contestRank, u16 *contestType, u16 *competitionType, u16 *monPartySlot)
{
    *contestRank = contest->unk_00.contestRank;
    *contestType = contest->unk_00.contestType;
    *competitionType = contest->unk_00.competitionType;
    *monPartySlot = contest->monPartySlot;
}

void Contest_LockAutoScrollForLinkContests(Contest *contest)
{
    SetLockTextWithAutoScroll(contest->isLinkContest);
}

void Contest_LockTextSpeed(Contest *contest)
{
    LockTextSpeed();
}

BOOL Contest_CheckPlayerMonHasRibbon(Contest *contest)
{
    u32 monDataRibbon = CalcMonDataRibbon(contest->unk_00.contestRank, contest->unk_00.contestType);

    if (Pokemon_GetValue(contest->playerMon, monDataRibbon, NULL) == FALSE) {
        return FALSE;
    }

    return TRUE;
}

void Contest_SetRibbonName(Contest *contest, StringTemplate *string, u32 idx, int unused)
{
    u32 ribbonID, ribbon;

    switch (contest->unk_00.contestType) {
    case CONTEST_TYPE_COOL:
        ribbonID = RIBBON_COOL + contest->unk_00.contestRank;
        break;
    case CONTEST_TYPE_BEAUTY:
        ribbonID = RIBBON_BEAUTY + contest->unk_00.contestRank;
        break;
    case CONTEST_TYPE_CUTE:
        ribbonID = RIBBON_CUTE + contest->unk_00.contestRank;
        break;
    case CONTEST_TYPE_SMART:
        ribbonID = RIBBON_SMART + contest->unk_00.contestRank;
        break;
    case CONTEST_TYPE_TOUGH:
        ribbonID = RIBBON_TOUGH + contest->unk_00.contestRank;
        break;
    default:
        GF_ASSERT(FALSE);
        return;
    }

    ribbon = Ribbon_GetData(ribbonID, RIBBON_DATA_NAME_ID);
    StringTemplate_SetRibbonName(string, idx, ribbon);
}

u32 Contest_CalcFirstTimeVictoryAccessoryReward(Contest *contest)
{
    u32 accessoryID = ACCESSORY_COUNT;

    if (contest->unk_00.unk_118[contest->unk_00.playerContestantID].contestPlacement > 0) {
        return 0xffff;
    }

    switch (contest->unk_00.contestType) {
    case CONTEST_TYPE_COOL:
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            accessoryID = ACCESSORY_RED_BARRETTE;
            break;
        case CONTEST_RANK_GREAT:
            accessoryID = ACCESSORY_RED_BALLOONS;
            break;
        case CONTEST_RANK_ULTRA:
            accessoryID = ACCESSORY_TOP_HAT;
            break;
        case CONTEST_RANK_MASTER:
            accessoryID = ACCESSORY_GOLD_PEDESTAL;
            break;
        }
        break;
    case CONTEST_TYPE_BEAUTY:
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            accessoryID = ACCESSORY_BLUE_BARRETTE;
            break;
        case CONTEST_RANK_GREAT:
            accessoryID = ACCESSORY_BLUE_BALLOONS;
            break;
        case CONTEST_RANK_ULTRA:
            accessoryID = ACCESSORY_SILK_VEIL;
            break;
        case CONTEST_RANK_MASTER:
            accessoryID = ACCESSORY_GLASS_STAGE;
            break;
        }
        break;
    case CONTEST_TYPE_CUTE:
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            accessoryID = ACCESSORY_PINK_BARRETTE;
            break;
        case CONTEST_RANK_GREAT:
            accessoryID = ACCESSORY_PINK_BALLOON;
            break;
        case CONTEST_RANK_ULTRA:
            accessoryID = ACCESSORY_LACE_HEADDRESS;
            break;
        case CONTEST_RANK_MASTER:
            accessoryID = ACCESSORY_FLOWER_STAGE;
            break;
        }
        break;
    case CONTEST_TYPE_SMART:
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            accessoryID = ACCESSORY_GREEN_BARRETTE;
            break;
        case CONTEST_RANK_GREAT:
            accessoryID = ACCESSORY_GREEN_BALLOONS;
            break;
        case CONTEST_RANK_ULTRA:
            accessoryID = ACCESSORY_PROFESSOR_HAT;
            break;
        case CONTEST_RANK_MASTER:
            accessoryID = ACCESSORY_CUBE_STAGE;
            break;
        }
        break;
    case CONTEST_TYPE_TOUGH:
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            accessoryID = ACCESSORY_YELLOW_BARRETTE;
            break;
        case CONTEST_RANK_GREAT:
            accessoryID = ACCESSORY_YELLOW_BALLOONS;
            break;
        case CONTEST_RANK_ULTRA:
            accessoryID = ACCESSORY_HEROIC_HEADBAND;
            break;
        case CONTEST_RANK_MASTER:
            accessoryID = ACCESSORY_AWARD_PODIUM;
            break;
        }
        break;
    }

    GF_ASSERT(accessoryID != ACCESSORY_COUNT);

    ImageClips *imageClips = SaveData_GetImageClips(contest->saveData);
    FashionCase *fashionCase = ImageClips_GetFashionCase(imageClips);

    if (!FashionCase_CanFitAccessoryCount(fashionCase, accessoryID, 1)) {
        return 0xffff;
    }

    return accessoryID;
}

void Contest_StartCameraFlashTask(Contest *contest, int contestantEntryNum)
{
    ContestCameraFlashTask *cameraFlashTask;

    GF_ASSERT(contest->cameraFlashTask == NULL);

    cameraFlashTask = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(ContestCameraFlashTask));
    MI_CpuClear8(cameraFlashTask, sizeof(ContestCameraFlashTask));
    cameraFlashTask->contestantID = Contest_ContestantEntryNumToContestantID(contestantEntryNum);

    int varianceIndex = contest->unk_00.unk_FC[cameraFlashTask->contestantID] & 1;

    if (contest->isLinkContest == TRUE) {
        cameraFlashTask->cameraFlashFrameDelays = sLinkMasterRankCameraFrameDelays[varianceIndex];
    } else {
        switch (contest->unk_00.contestRank) {
        case CONTEST_RANK_NORMAL:
            cameraFlashTask->cameraFlashFrameDelays = sNormalRankCameraFrameDelays[varianceIndex];
            break;
        case CONTEST_RANK_GREAT:
            cameraFlashTask->cameraFlashFrameDelays = sGreatRankCameraFrameDelays[varianceIndex];
            break;
        case CONTEST_RANK_ULTRA:
            cameraFlashTask->cameraFlashFrameDelays = sUltraRankCameraFrameDelays[varianceIndex];
            break;
        case CONTEST_RANK_MASTER:
        default:
            cameraFlashTask->cameraFlashFrameDelays = sLinkMasterRankCameraFrameDelays[varianceIndex];
            break;
        }
    }

    cameraFlashTask->sysTask = SysTask_Start(SysTask_DoContestCameraFlash, contest, 100);
    contest->cameraFlashTask = cameraFlashTask;
}

BOOL Contest_CameraFlashTaskDone(Contest *contest)
{
    return contest->cameraFlashTask == NULL;
}

void SysTask_DoContestCameraFlash(SysTask *sysTask, void *contestParam)
{
    Contest *contest = contestParam;
    ContestCameraFlashTask *cameraFlashTask = contest->cameraFlashTask;

    if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN) == FALSE) {
        return;
    }

    switch (cameraFlashTask->state) {
    case 0:
        cameraFlashTask->frameCounter++;

        if (cameraFlashTask->frameCounter > cameraFlashTask->cameraFlashFrameDelays[cameraFlashTask->flashCounter]) {
            BrightnessController_StartTransition(6, 0, 4, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, BRIGHTNESS_MAIN_SCREEN);
            Sound_PlayEffect(SEQ_SE_DP_KATI_sseq_1); // camera shutter sound
            cameraFlashTask->flashCounter++;
            cameraFlashTask->frameCounter = 0;

            if (cameraFlashTask->cameraFlashFrameDelays[cameraFlashTask->flashCounter] == CAMERA_FLASH_FRAME_DELAY_ARRAY_TERMINATOR) {
                cameraFlashTask->state++;
            }
        }
        break;
    default:
        Heap_Free(contest->cameraFlashTask);
        contest->cameraFlashTask = NULL;
        SysTask_Done(sysTask);
        return;
    }
}

void sub_02094BB4(Contest *contest, int *destWinningContestantEntryNum, BOOL *destIsLinkContest, int *param3, BOOL *destIsPracticeCompetition, int *param5)
{
    int winningContestantID;
    int contestantID;

    for (contestantID = 0; contestantID < CONTEST_NUM_PARTICIPANTS; contestantID++) {
        if (contest->unk_00.unk_118[contestantID].contestPlacement == 0) {
            break;
        }
    }

    winningContestantID = contestantID;

    *destWinningContestantEntryNum = Contest_ContestantIDToContestantEntryNum(winningContestantID);
    *destIsLinkContest = contest->isLinkContest;

    if (winningContestantID >= contest->unk_00.connectionCount) {
        *param3 = 1;
    } else {
        *param3 = 0;
    }

    *destIsPracticeCompetition = FALSE;
    *param5 = 0;

    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_PRACTICE_ACTING:
        *destIsPracticeCompetition = TRUE;
        break;
    case CONTEST_COMPETITION_VISUAL:
    case CONTEST_COMPETITION_DANCE:
    case CONTEST_COMPETITION_ACTING:
        *param5 = 1;
        break;
    }
}

void Contest_EndContest(Contest *contest, SaveData *saveData, u32 mapID, JournalEntry *journalEntry);

void Contest_SetLCRNGSeed(Contest *contest);

u16 Contest_GetRNGNext(Contest *contest);

u16 Contest_GetSeededRNGNext(u32 seed, u32 *destRNGVal);

void sub_02094EB4(Contest *contest, int contestantID, UnkStruct_ov6_02248DD8 *param2);
