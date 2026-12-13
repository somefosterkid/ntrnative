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

void CommPlayer_Destroy(int netId, BOOL param1, BOOL param2)
{
    if (sCommPlayerManager == NULL) {
        return;
    }

    MI_CpuClear8(sCommPlayerManager->talkCount, MAX_CONNECTED_PLAYERS);

    UndergroundPlayer_StopDisplayingEmote(netId);

    if (sCommPlayerManager->playerAvatar[netId] != NULL) {
        if (sCommPlayerManager->fieldSystem->playerAvatar != sCommPlayerManager->playerAvatar[netId]) {
            if (sCommPlayerManager->isUnderground || param2) {
                PlayerAvatar_Delete(sCommPlayerManager->playerAvatar[netId]);
            } else {
                PlayerAvatar_Free(sCommPlayerManager->playerAvatar[netId]);
            }
        }

        sCommPlayerManager->playerAvatar[netId] = NULL;
    }

    if ((sCommPlayerManager->isActive[netId]) && (!param1)) {
        sCommPlayerManager->isActive[netId] = 0;
    }

    sCommPlayerManager->movementChanged[netId] = 1;

    if (!param1) {
        UndergroundPlayer_DeleteHeldFlagDataClient(netId);
        sCommPlayerManager->emote[netId] = 0;
    }
}

