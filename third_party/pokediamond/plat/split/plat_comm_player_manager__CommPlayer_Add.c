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

PlayerAvatar *PlayerAvatar_CreateWithParams(MapObjectManager *mapObjMan, int x, int z, int dir, int playerState, int gender, PlayerData *playerData);

void CommPlayer_Add(u8 netId)
{
    PlayerAvatar *playerAvatar;

    if (sCommPlayerManager->playerAvatar[netId] != NULL) {
        return;
    }

    if (sCommPlayerManager->isDisabled) {
        return;
    }

    TrainerInfo *trainerInfo = CommInfo_TrainerInfo(netId);

    if (trainerInfo) {
        if (!sCommPlayerManager->isUnderground && netId != CommSys_CurNetId()) {
            MapObject *obj = MapObjMan_LocalMapObjByIndex(sCommPlayerManager->fieldSystem->mapObjMan, 0xff + netId + 1);

            if (obj != NULL) {
                MapObject_Delete(obj);
            }
        }

        playerAvatar = PlayerAvatar_CreateWithParams(sCommPlayerManager->fieldSystem->mapObjMan, sCommPlayerManager->playerLocation[netId].x, sCommPlayerManager->playerLocation[netId].z, sCommPlayerManager->playerLocation[netId].dir, 0x0, TrainerInfo_Gender(trainerInfo), NULL);

        GF_ASSERT(playerAvatar != NULL);
        sCommPlayerManager->playerAvatar[netId] = playerAvatar;

        MapObject_SetLocalID(PlayerAvatar_GetMapObject(playerAvatar), 0xff + netId + 1);

        if (sCommPlayerManager->isUnderground) {
            UndergroundMan_SetLeftUndergroundMessage(netId);
        }

        if (sCommPlayerManager->isUnderground && !sCommPlayerManager->isActive[netId]) {
            if (!sCommPlayerManager->isDisabled) {
                ov5_021F5634(sCommPlayerManager->fieldSystem, sCommPlayerManager->playerLocation[netId].x, 0, sCommPlayerManager->playerLocation[netId].z);
            }

            sCommPlayerManager->isActive[netId] = TRUE;
        } else if (!sCommPlayerManager->isUnderground) {
            sCommPlayerManager->isActive[netId] = TRUE;
        }
    }
}
