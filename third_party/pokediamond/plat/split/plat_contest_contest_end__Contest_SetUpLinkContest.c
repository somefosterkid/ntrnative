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

BOOL Contest_SetUpLinkContest(Contest *contest)
{
    if (CommSys_IsInitialized() == FALSE) {
        return FALSE;
    }

    contest->isLinkContest = TRUE;

    int connectionCount = CommSys_ConnectedCount();
    int netID = CommSys_CurNetId();

    {
        int i;
        TrainerInfo *connectedTrainerInfo;

        for (i = 0; i < connectionCount; i++) {
            connectedTrainerInfo = CommInfo_TrainerInfo(i);
            GF_ASSERT(connectedTrainerInfo != NULL);

            if (TrainerInfo_IsMainStoryCleared(connectedTrainerInfo) == FALSE) {
                break;
            }
        }

        if (i != connectionCount) {
            contest->isGameCompleted = FALSE;
        } else {
            contest->isGameCompleted = TRUE;
        }

        for (i = 0; i < connectionCount; i++) {
            connectedTrainerInfo = CommInfo_TrainerInfo(i);
            GF_ASSERT(connectedTrainerInfo != NULL);

            if (TrainerInfo_HasNationalDex(connectedTrainerInfo) == FALSE) {
                break;
            }
        }

        if (i != connectionCount) {
            contest->isNatDexObtained = FALSE;
        } else {
            contest->isNatDexObtained = TRUE;
        }

        sub_020939E0(contest, contest->isGameCompleted, contest->isNatDexObtained);
    }

    contest->unk_00.unk_114 = netID;
    contest->unk_00.npcCount = CONTEST_NUM_PARTICIPANTS - connectionCount;
    contest->unk_00.connectionCount = connectionCount;
    contest->unk_00.playerContestantID = netID;
    contest->unk_00.unk_115 = 100;
    contest->unk_00.unk_112 = sub_02095A74(contest->unk_00.contestRank, TRUE);

    sub_02095AF0(contest);

    contest->commTask = SysTask_Start(sub_02093C6C, contest, 10);

    return TRUE;
}

void Contest_EndContest(Contest *contest, SaveData *saveData, u32 mapID, JournalEntry *journalEntry);
