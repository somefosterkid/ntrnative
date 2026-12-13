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

BOOL UndergroundPlayer_TalkHeldFlagCheck(int netID, int targetNetID, BOOL blockInteraction)
{
    FlagEvent event;

    if (blockInteraction & 0x1) {
        event.type = FLAG_EVENT_TALK;
    } else if (UndergroundPlayer_IsHoldingFlag(netID)) {
        event.type = FLAG_EVENT_TALK;
    } else {
        if (targetNetID == NETID_NONE) {
            return FALSE;
        } else if (!UndergroundPlayer_IsHoldingFlag(targetNetID)) {
            return FALSE;
        } else {
            event.type = FLAG_EVENT_STEAL;
            UndergroundPlayer_Freeze2Seconds(targetNetID);
        }
    }

    event.netID = netID;
    event.targetNetID = targetNetID;

    CommPlayerMan_SetMovementEnabled(netID, FALSE);
    CommSys_SendDataFixedSizeServer(85, &event);

    return TRUE;
}

BOOL UndergroundPlayer_BuriedObjectHeldFlagCheck(int netID)
{
    FlagEvent event;

    if (UndergroundPlayer_IsHoldingFlag(netID)) {
        event.type = FLAG_EVENT_BURIED_OBJECT;
    } else {
        return FALSE;
    }

    event.netID = netID;
    CommSys_SendDataFixedSizeServer(85, &event);

    return TRUE;
}

void UndergroundPlayer_HandleCurrentPlayerLosingFlag(FlagEvent *event, BOOL takerIsNotFlagOwner, UndergroundRecord *unused);

void UndergroundPlayer_ProcessFlagEvent(int unused0, int unused1, void *data, void *unused3);

void UndergroundPlayer_ClearHeldFlagInfo(void);

u8 *UndergroundPlayer_GetHeldFlagInfoBuffer(int unused0, void *unused1, int unused2);

void UndergroundPlayer_SendHeldFlagOwnerInfo(void);

int CommPacketSizeOf_TrainerInfo(void);

void UndergroundPlayer_ProcessHeldFlagOwnerInfo(int flagOwnerNetID, int unused1, void *data, void *unused3);

void UndergroundPlayer_ProcessHeldFlagOwnerInfoServer(int unused0, int unused1, void *data, void *unused3);

int CommPacketSizeOf_HeldFlagInfo(void);

void UndergroundPlayer_ProcessHeldFlagOwnerInfoAck(int unused0, int unused1, void *data, void *unused3);

BOOL UndergroundPlayer_HaveLinksReceivedHeldFlagData(void);

void UndergroundPlayer_ResetHeldFlagInfo(void);

BOOL UndergroundPlayer_IsAffectedByTrap(int netID);

void UndergroundPlayer_ProcessVendorTalk(int netID, int unused1, void *unused2, void *unused3);

void UndergroundPlayer_ProcessVendorTalkServer(int unused0, int unused1, void *data, void *unused3);

int UndergroundPlayer_GetXPos(int netID);

int UndergroundPlayer_GetZPos(int netID);

void UndergroundPlayer_UpdateStatus(int netID, int status);

void UndergroundPlayer_RevertStatusToNormal(int netID);

void UndergroundPlayer_MoveToFromSecretBaseServer(int netID, int x, int z, int dir);

void UndergroundPlayer_MoveToFromSecretBaseClient(int netID, int x, int z, int dir);

BOOL UndergroundPlayer_DeleteHeldFlagDataClient(int netID);

BOOL UndergroundPlayer_IsHoldingFlag(int netID);

BOOL UndergroundPlayer_TryTakeFlagFromBase(int flagTakerNetID, int flagOwnerNetID);

void UndergroundPlayer_StopDisplayingEmote(int netID);

void UndergroundPlayer_HandleEmoteDisplay(int netID);

void UndergroundPlayer_AddExclamationEmote(int netID);

void UndergroundPlayer_AddOKEmote(int netID);

void UndergroundPlayer_RemoveEmote(int netID);
