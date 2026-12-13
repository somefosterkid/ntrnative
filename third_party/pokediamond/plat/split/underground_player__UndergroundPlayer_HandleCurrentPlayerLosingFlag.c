#include "pch/global_pch.h"
#include "underground/player.h"

#include <limits.h>
#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_defs/comm_player_location.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F50BC.h"
#include "overlay005/ov5_021F5284.h"
#include "overlay005/ov5_021F5428.h"
#include "overlay005/ov5_021F55CC.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/player_status.h"
#include "underground/player_talk.h"
#include "underground/secret_bases.h"
#include "underground/text_printer.h"

#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_system.h"
#include "game_records.h"
#include "heap.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "vars_flags.h"

#include "res/text/bank/underground_capture_flag.h"
#include "res/text/bank/underground_common.h"

typedef struct OpenMenuEvent {
    u8 result;
    u8 netID;
} OpenMenuEvent;

typedef struct FlagEvent {
    u8 type;
    u8 netID; // netID of player initiating the event
    u8 targetNetID; // netID of player the initiator interacted with, if applicable
} FlagEvent;

typedef struct FreezeContext {
    int timer;
    int netID;
} FreezeContext;

enum OpenMenuResult {
    MENU_RESULT_SUCCESS = 1,
    MENU_RESULT_FAIL,
    MENU_RESULT_HOLDING_FLAG,
};

void UndergroundPlayer_DeleteAllPlayers(void);

void UndergroundPlayer_ProcessRegisteredFlag(int netID);

BOOL UndergroundPlayer_TryTransferFlag(int flagReceiverNetID, int flagHolderNetID);

void UndergroundPlayer_ResumeFieldSystemCallback(int unused);

void UndergroundPlayer_ResumeFieldSystemCallback2(int unused);

void UndergroundPlayer_TalkWithFlagTextCallback(int unused);

void UndergroundPlayer_BuriedObjectWithFlagTextCallback(int unused);

void UndergroundPlayer_StealFlagTextCallback(int unused);

void UndergroundPlayer_CloseMenuCallback(int unused);

void UndergroundPlayer_ProcessOpenMenuRequest(int netID, int unused1, void *unused2, void *unused3);

void UndergroundPlayer_ProcessOpenMenuEvent(int unused0, int unused1, void *data, void *unused3);

void UndergroundPlayer_ProcessTalkEvent(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_FlagEvent(void);

void UndergroundPlayer_ProcessFlagEventType(int netID, int unused1, void *data, void *unused3);

void UndergroundPlayer_LostFlagTextCallback(int unused);

void UndergroundPlayer_UnfreezeCountdown(SysTask *sysTask, void *data);

void UndergroundPlayer_Freeze2Seconds(int netID);

extern CommPlayerManager *sCommPlayerManager;

void UndergroundPlayer_HandleCurrentPlayerLosingFlag(FlagEvent *event, BOOL takerIsNotFlagOwner, UndergroundRecord *unused)
{
    UndergroundMan_ForceEndCurrentSysTask();

    sub_02057FC4(FALSE);
    CommPlayerMan_PauseFieldSystemWithContextBit(PAUSE_BIT_LOST_FLAG);

    UndergroundTextPrinter_SetPlayerNameIndex0(UndergroundMan_GetCaptureFlagTextPrinter(), CommInfo_TrainerInfo(event->netID));

    if (takerIsNotFlagOwner) {
        sCommPlayerManager->emote[CommSys_CurNetId()] = EMOTE_NONE;
        UndergroundPlayer_RemoveEmote(CommSys_CurNetId());
        UndergroundPlayer_AddExclamationEmote(CommSys_CurNetId());
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_PlayerTookAwayYourFlag, TRUE, UndergroundPlayer_LostFlagTextCallback);
    } else {
        UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_PlayerTookBackTheFlag, TRUE, UndergroundPlayer_LostFlagTextCallback);
    }

    Sound_FadeOutAndPlayBGM(4, SEQ_TANKOU_sseq, 60, 0, 0xFF, NULL);
    Sound_PlayEffect(SEQ_SE_DP_CARD10_sseq);
}

void UndergroundPlayer_ProcessFlagEvent(int unused0, int unused1, void *data, void *unused3)
{
    FlagEvent *event = data;
    UndergroundRecord *undergroundRecord = SaveData_GetUndergroundRecord(FieldSystem_GetSaveData(sCommPlayerManager->fieldSystem));

    switch (event->type) {
    case FLAG_EVENT_DISCARD:
        if (sCommPlayerManager->heldFlagOwnerInfo[event->netID]) {
            UndergroundPlayer_DeleteHeldFlagDataClient(event->netID);
            UndergroundPlayer_RemoveEmote(event->netID);

            if (event->netID == CommSys_CurNetId()) {
                CommPlayerMan_PauseFieldSystem();
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_DiscardedFlag, TRUE, UndergroundPlayer_ResumeFieldSystemCallback2);
                Sound_FadeOutAndPlayBGM(4, SEQ_TANKOU_sseq, 60, 0, 0xFF, NULL);
            }
        }
        break;
    case FLAG_EVENT_STEAL:
        if (CommInfo_TrainerInfo(event->netID) == NULL) {
            UndergroundPlayer_DeleteHeldFlagDataClient(event->targetNetID);
            return;
        }

        if (sCommPlayerManager->heldFlagOwnerInfo[event->targetNetID] == NULL) {
            if (event->netID == CommSys_CurNetId()) {
                CommPlayerMan_ResumeFieldSystem();
            }

            return;
        }

        if (TrainerInfo_Equals(sCommPlayerManager->heldFlagOwnerInfo[event->targetNetID], CommInfo_TrainerInfo(event->netID)) == TRUE) {
            UndergroundPlayer_DeleteHeldFlagDataClient(event->targetNetID);

            if (event->netID == CommSys_CurNetId()) {
                UndergroundRecord_IncrementFlagsRecovered(undergroundRecord);
                CommPlayerMan_PauseFieldSystem();
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_YouTookBackTheFlag, TRUE, UndergroundPlayer_ResumeFieldSystemCallback);
                Sound_PlayEffect(SEQ_SE_DP_UG_021_sseq);
            } else if (event->targetNetID == CommSys_CurNetId()) {
                UndergroundPlayer_HandleCurrentPlayerLosingFlag(event, FALSE, undergroundRecord);
            }

            SecretBases_QueueTookBackFlagMessage(event->netID);
        } else if (UndergroundPlayer_TryTransferFlag(event->netID, event->targetNetID)) {
            if (event->netID == CommSys_CurNetId()) {
                UndergroundRecord_IncrementFlagsStolen(undergroundRecord);
                CommPlayerMan_PauseFieldSystemWithContextBit(PAUSE_BIT_STOLE_FLAG);
                UndergroundTextPrinter_SetPlayerNameIndex0(UndergroundMan_GetCaptureFlagTextPrinter(), CommInfo_TrainerInfo(event->targetNetID));
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_TookAFlagFromPlayer, TRUE, UndergroundPlayer_StealFlagTextCallback);
                Sound_PlayBGM(SEQ_HATANIGE_sseq);
                Sound_PlayEffect(SEQ_SE_DP_UG_021_sseq);
            } else if (event->targetNetID == CommSys_CurNetId()) {
                UndergroundPlayer_HandleCurrentPlayerLosingFlag(event, TRUE, undergroundRecord);
            }

            SecretBases_QueueTookFlagMessage(event->netID, event->targetNetID);
        }
        break;
    case FLAG_EVENT_TALK:
        if (event->netID == CommSys_CurNetId()) {
            CommPlayerMan_PauseFieldSystemWithContextBit(PAUSE_BIT_TALK_WITH_FLAG);
            UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_NoTimeToChat, TRUE, UndergroundPlayer_TalkWithFlagTextCallback);
        }
        break;
    case FLAG_EVENT_BURIED_OBJECT:
        if (event->netID == CommSys_CurNetId()) {
            CommPlayerMan_PauseFieldSystemWithContextBit(PAUSE_BIT_BURIED_OBJECT_WITH_FLAG);
            UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_SomethingBuriedButHoldingFlag, TRUE, UndergroundPlayer_BuriedObjectWithFlagTextCallback);
        }
        break;
    case FLAG_EVENT_REGISTER:
        sCommPlayerManager->emote[event->netID] = EMOTE_NONE;
        UndergroundPlayer_RemoveEmote(event->netID);

        if (event->netID == CommSys_CurNetId()) {
            UndergroundRecord *undergroundRecord = SaveData_GetUndergroundRecord(FieldSystem_GetSaveData(sCommPlayerManager->fieldSystem));
            u8 prevFlagRank = UndergroundRecord_GetFlagRank(undergroundRecord);

            UndergroundRecord_IncrementCapturedFlagCount(undergroundRecord);
            SystemFlag_SetDeliveredStolenFlag(SaveData_GetVarsFlags(sCommPlayerManager->fieldSystem->saveData));

            if (sCommPlayerManager->heldFlagOwnerInfo[event->netID]) {
                TVSegment_Save_CaptureTheFlagDigest_TakeFlag(sCommPlayerManager->fieldSystem, sCommPlayerManager->heldFlagOwnerInfo[event->netID]);

                if (sCommPlayerManager->flagsRegisteredInCurrentSession != USHRT_MAX) {
                    sCommPlayerManager->flagsRegisteredInCurrentSession++;
                }
            }

            CommPlayerMan_PauseFieldSystem();
            Sound_PlayEffect(SEQ_SE_DP_UG_027_sseq);

            if (prevFlagRank == UndergroundRecord_GetFlagRank(undergroundRecord)) {
                UndergroundTextPrinter_PrintText(UndergroundMan_GetCaptureFlagTextPrinter(), UndergroundCaptureFlag_Text_ObtainedFlagWasRegistered, TRUE, UndergroundPlayer_ResumeFieldSystemCallback);
            } else {
                CommSys_SendDataFixedSize(96, &prevFlagRank);
            }

            Sound_FadeOutAndPlayBGM(4, SEQ_TANKOU_sseq, 60, 0, 0xFF, NULL);
        }

        if (sCommPlayerManager->heldFlagOwnerInfo[event->netID]) {
            if (TrainerInfo_Equals(sCommPlayerManager->heldFlagOwnerInfo[event->netID], CommInfo_TrainerInfo(CommSys_CurNetId())) == TRUE) {
                TVSegment_Save_CaptureTheFlagDigest_LoseFlag(sCommPlayerManager->fieldSystem, CommInfo_TrainerInfo(event->netID));
            }
        }

        UndergroundPlayer_ProcessRegisteredFlag(event->netID);
        break;
    }
}
