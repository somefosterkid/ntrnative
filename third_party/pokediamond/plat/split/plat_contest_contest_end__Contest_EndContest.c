#include "pch/global_pch.h"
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


#include "../notwin/contest_dp.h"

BOOL Contest_SetUpLinkContest(Contest *contest);
void sub_02093C6C(SysTask *sysTask, void *param1);
void sub_020939E0(Contest *contest, int isGameCompleted, int isNatDexObtained);
void Contest_EndContest(Contest *contest, SaveData *saveData, u32 mapID, JournalEntry *journalEntry);

BOOL Contest_SetUpLinkContest(Contest *contest);

void Contest_EndContest(Contest *contest, SaveData *saveData, u32 mapID, JournalEntry *journalEntry)
{
    BOOL ribbonWon = FALSE;

    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_VISUAL:
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_DANCE:
    case CONTEST_COMPETITION_PRACTICE_ACTING:
    case CONTEST_COMPETITION_ACTING:
        return;
    }

    if (contest->isLinkContest == FALSE) {
        VarsFlags *varsFlags = SaveData_GetVarsFlags(contest->saveData);

        if (contest->unk_00.competitionType == CONTEST_COMPETITION_LINK_OR_OFFICIAL && contest->unk_00.contestRank >= CONTEST_RANK_MASTER && Contest_GetPlayerContestPlacement(contest) == 0
            && SystemFlag_CheckContestMaster(varsFlags, contest->unk_00.contestType) == FALSE) {
            SystemFlag_SetContestMaster(varsFlags, contest->unk_00.contestType);
        }

        if (Contest_GetPlayerContestPlacement(contest) == 0) {
            u8 v3 = 1;
            int monDataRibbon = CalcMonDataRibbon(contest->unk_00.contestRank, contest->unk_00.contestType);

            if (Pokemon_GetValue(contest->playerMon, monDataRibbon, NULL) == 0) {
                ribbonWon = TRUE;
            }

            Pokemon_SetValue(contest->playerMon, monDataRibbon, &v3);
        }

        TVBroadcast *broadcast = SaveData_GetTVBroadcast(contest->saveData);
        TVBroadcast_SetContestHallShowInfo(broadcast, contest->playerMon, contest->unk_00.contestType, contest->unk_00.contestRank, contest->unk_00.unk_118[contest->unk_00.playerContestantID].contestPlacement + 1);

        GameRecords *gameRecords = SaveData_GetGameRecords(contest->saveData);
        GameRecords_IncrementRecordValue(gameRecords, RECORD_SUPER_CONTEST_PARTICIPATIONS);

        if (Contest_GetPlayerContestPlacement(contest) == 0) {
            GameRecords_IncrementRecordValue(gameRecords, RECORD_OFFICIAL_CONTEST_WINS);
            GameRecords_IncrementTrainerScore(gameRecords, TRAINER_SCORE_EVENT_WIN_OFFICIAL_CONTEST);
        }

        if (ribbonWon == TRUE) {
            GameRecords_IncrementRecordValue(gameRecords, RECORD_RIBBONS_WON);
        }

        Pokedex *pokedex = SaveData_GetPokedex(contest->saveData);

        for (int i = contest->unk_00.connectionCount; i < CONTEST_NUM_PARTICIPANTS; i++) {
            Pokedex_Encounter(pokedex, contest->unk_00.contestMons[i]);
        }
    } else {
        LinkContestRecords_IncrementSavaData(contest->saveData, contest->unk_00.contestType, contest->unk_00.unk_118[contest->unk_00.playerContestantID].contestPlacement);

        GameRecords *records = SaveData_GetGameRecords(contest->saveData);
        GameRecords_IncrementRecordValue(records, RECORD_LINK_CONTEST_PARTICIPATIONS);

        if (Contest_GetPlayerContestPlacement(contest) == 0) {
            GameRecords_IncrementRecordValue(records, RECORD_LINK_CONTEST_WINS);
            GameRecords_IncrementTrainerScore(records, TRAINER_SCORE_EVENT_WIN_LINK_CONTEST);
        }

        void *journalEntryOnlineEvent = JournalEntry_CreateEventPlacedInContest(contest->unk_00.unk_118[contest->unk_00.playerContestantID].contestPlacement + 1, HEAP_ID_FIELD2);
        JournalEntry *unused = SaveData_GetJournal(contest->saveData);

        JournalEntry_SaveData(journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
    }

    if (Contest_GetPlayerContestPlacement(contest) == 0) {
        ImageClips *imageClips = SaveData_GetImageClips(contest->saveData);
        UnkStruct_02029C88 *v12 = sub_02029CD0(imageClips, contest->unk_00.contestType);

        sub_0202A25C(v12);
        sub_0202A390(v12, contest->unk_00.unk_E8[contest->unk_00.playerContestantID]);
        sub_0202A240(v12);
    }

    if (Contest_GetPlayerContestPlacement(contest) == 0) {
        Pokemon_UpdateFriendship(contest->playerMon, FRIENDSHIP_EVENT_CONTEST_WIN, mapID);
    }
}
