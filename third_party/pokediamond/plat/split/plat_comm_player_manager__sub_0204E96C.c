#include "comm_player_manager.h"

#include <nitro.h>
#include <nitro/os.h>
#include <nnsys/g3d/glbstate.h>
#include <string.h>

#include "constants/communication/comm_packets.h"
#include "constants/heap.h"
#include "generated/movement_actions.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/map_object.h"
#include "struct_defs/comm_player_location.h"
#include "struct_defs/struct_020590C4.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F55CC.h"
#include "underground/comm_manager.h"
#include "underground/manager.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/player_status.h"
#include "underground/secret_bases.h"
#include "underground/traps.h"

#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_system.h"
#include "game_records.h"
#include "heap.h"
#include "location.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "player_avatar.h"
#include "player_move.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "unk_020655F4.h"

int CommPlayerMan_GetSlideMovementSpeed(int param0, int param1);
BOOL CommPlayer_MoveSlide(int netId, int param1);
BOOL CommPlayer_SlideAnimation(int netId, int param1, int unused, int animSpeed);
void CommPlayer_SendDataTask(void *data);
void sub_02057C2C(void *data);
void CommPlayer_Add(u8 netId);
void CommPlayer_Move(SysTask *unused0, void *unused1);
void Task_CommPlayerManagerRun(SysTask *task, void *data);
void sub_02057EF8(void *unused);
void CommPlayer_MoveClient(int netId);
void sub_020591A8(void);

extern CommPlayerManager *sCommPlayerManager;

CommPlayerManager *CommPlayerMan_Get(void);

#include "underground/player_talk.h"
#include "underground/text_printer.h"
#include "system_vars.h"
#include "vars_flags.h"
#include "res/text/bank/underground_common.h"

void UndergroundPlayer_ResumeFieldSystemCallback(int unused);
void UndergroundPlayer_CloseMenuCallback(int unused);

void UndergroundPlayer_ResumeFieldSystemCallback(int unused);
void UndergroundPlayer_CloseMenuCallback(int unused);

void sub_0204E96C(int unused0, int unused1, void *data, void *unused3)
{
    TalkEvent *event = data;
    VarsFlags *varsFlags = SaveData_GetVarsFlags(sCommPlayerManager->fieldSystem->saveData);

    GF_ASSERT(event->netID < MAX_CONNECTED_PLAYERS);

    if (event->result == TALK_RESULT_MINING && event->netID == CommSys_CurNetId()) {
        CommPlayerMan_PauseFieldSystem();
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_ImDiggingRightNow, TRUE, UndergroundPlayer_ResumeFieldSystemCallback);
    }

    if (event->result == TALK_RESULT_SUCCESS) {
        CommPlayer_LookTowards(event->netID, event->talkTargetNetID);
    }

    if (event->result == TALK_RESULT_SUCCESS && event->netID == CommSys_CurNetId()) {
        UndergroundTalk_Start(event->talkTargetNetID, UndergroundPlayer_CloseMenuCallback, sCommPlayerManager->fieldSystem);

        sCommPlayerManager->dummy.field0 = event->netID;
        sCommPlayerManager->dummy.field1 = event->talkTargetNetID;
        sCommPlayerManager->dummy.field2 = 0;
        sCommPlayerManager->dummy.field3 = 0;

        if (sCommPlayerManager->talkCount[event->talkTargetNetID] == 0) {
            UndergroundRecord_IncrementPeopleMet(SaveData_GetUndergroundRecord(FieldSystem_GetSaveData(sCommPlayerManager->fieldSystem)), event->talkTargetNetID);
            SystemVars_SetSpiritombCounter(varsFlags, SystemVars_GetSpiritombCounter(varsFlags) + 1);
            SystemVars_SetUndergroundTalkCounter(varsFlags, SystemVars_GetUndergroundTalkCounter(varsFlags) + 1);

            sCommPlayerManager->talkCount[event->talkTargetNetID]++;
        }
    }

    if (event->result == TALK_RESULT_SUCCESS && event->talkTargetNetID == CommSys_CurNetId()) {
        UndergroundTalkResponse_Start(event->talkTargetNetID, event->netID, sCommPlayerManager->fieldSystem);
    }

    if (event->result == TALK_RESULT_FAIL && event->netID == CommSys_CurNetId()) {
        CommPlayerMan_PauseFieldSystem();
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), UndergroundCommon_Text_PersonSeemsOccupied, TRUE, UndergroundPlayer_ResumeFieldSystemCallback);
    }

    if (event->result == TALK_RESULT_SUCCESS) {
        UndergroundMan_SetLinkTalkedTo(event->netID, event->talkTargetNetID);
    }
}
