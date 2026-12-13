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

void sub_0204F9BC(int flagOwnerNetID, int unused1, void *data, void *unused3)
{
    const TrainerInfo *flagOwnerInfo = data;
    u8 buffer = flagOwnerNetID;

    if (sCommPlayerManager) {
        TrainerInfo_Copy(flagOwnerInfo, (TrainerInfo *)sCommPlayerManager->heldFlagInfo[flagOwnerNetID].ownerInfo);

        String *name = TrainerInfo_NameNewString(flagOwnerInfo, HEAP_ID_COMMUNICATION);

        if (String_Length(name) != 0) {
            sCommPlayerManager->heldFlagInfo[flagOwnerNetID].netID = flagOwnerNetID;
        }

        for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
            if (sCommPlayerManager->heldFlagInfo[netID].netID != NETID_NONE) {
                sCommPlayerManager->heldFlagInfo[netID].netID = netID;
                CommSys_SendDataHugeServer(92, &sCommPlayerManager->heldFlagInfo[netID], sizeof(HeldFlagInfo));
            }
        }

        CommSys_SendDataServer(93, &buffer, sizeof(u8));
        String_Free(name);

        sCommPlayerManager->updatingHeldFlags = TRUE;
    } else {
        GF_ASSERT(FALSE);
    }
}
