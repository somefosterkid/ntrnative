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

void CommPlayer_RecvLocationAndInit(int netId, int size, void *src, void *unused)
{
    u8 *buffer = (u8 *)src;
    CommPlayerLocation *playerLocation;
    int netJd = buffer[0] & 0xf;

    if (sCommPlayerManager == NULL) {
        return;
    }


    playerLocation = &sCommPlayerManager->playerLocation[netJd];

    if (buffer[2] & 0x80) {
        playerLocation->collisionFlag = 1;
    } else {
        playerLocation->collisionFlag = 0;
    }

    playerLocation->x = 0;
    playerLocation->z = 0;
    playerLocation->x += ((u32)buffer[1]) & 0xff;
    playerLocation->x += ((u32)buffer[2] << 8) & 0x100;
    playerLocation->z += ((u32)buffer[3]) & 0xff;
    playerLocation->z += ((u32)buffer[2] << 7) & 0x100;
    playerLocation->dir = ((buffer[0] >> 4) & 0x3);
    playerLocation->moveSpeed = ((buffer[0] >> 6) & 0x3);

    CommPlayer_Add(netJd);
}

