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

void sub_02057260(PlayerAvatar *playerAvatar, int movementAction);

void CommPlayer_MoveClient(int netId)
{
    u16 pad = 0;
    CommPlayerLocation *playerLocation = &sCommPlayerManager->playerLocation[netId];
    PlayerAvatar *playerAvatar;
    int moveSpeed;

    if (sCommPlayerManager->moveTimer[netId] != 0) {
        sCommPlayerManager->moveTimer[netId]--;
        return;
    }

    if ((playerLocation->x == 0xffff) || (playerLocation->z == 0xffff)) {
        return;
    }

    if (sCommPlayerManager->isDisabled) {
        return;
    }

    if (!sCommPlayerManager->isUnderground) {
        if (netId == CommSys_CurNetId()) {
            if (!sCommPlayerManager->unk_2C1) {
                return;
            }
        }
    }

    playerAvatar = sCommPlayerManager->playerAvatar[netId];

    if (playerAvatar) {
        int dx = PlayerAvatar_GetXPos(playerAvatar) - playerLocation->x;
        int dy = PlayerAvatar_GetZPos(playerAvatar) - playerLocation->z;
        int dir = PlayerAvatar_GetFacingDir(playerAvatar);

        if ((dx == 0) && (dy == 0)) {
            pad = 0;
        } else if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                pad = PAD_KEY_LEFT;
            } else {
                pad = PAD_KEY_RIGHT;
            }
        } else {
            if (dy > 0) {
                pad = PAD_KEY_UP;
            } else {
                pad = PAD_KEY_DOWN;
            }
        }

        if (abs(dx) + abs(dy) > 2) {
        }

        if (CommPlayer_SlideAnimation(netId, pad, pad, playerLocation->moveSpeed)) {
            return;
        }

        u32 animCode = 0xff;
        int v10;

        moveSpeed = playerLocation->moveSpeed;

        switch (playerLocation->moveSpeed) {
        case 0:
            v10 = 5;
            break;
        case 1:
            v10 = 4;
            pad |= PAD_BUTTON_B;
            break;
        case 2:
            v10 = 2;
            break;
        case 3:
            v10 = 1;
            break;
        }

        if (sCommPlayerManager->forceDirTimer && (netId == CommSys_CurNetId())) {
            sCommPlayerManager->forceDirTimer--;
        } else if (!CommSys_IsSendingMovementData() && sCommPlayerManager->isUnderground && (netId == CommSys_CurNetId())) {
            animCode = PlayerAvatar_GetMovementActionAnimCode(playerAvatar, pad, pad, v10, 1, 0);
        } else if (((pad & ~PAD_BUTTON_B) == 0) && (playerLocation->collisionFlag)) {
            moveSpeed = 3;

            switch (playerLocation->dir) {
            case DIR_NORTH:
                animCode = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH;
                break;
            case DIR_SOUTH:
            default:
                animCode = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_SOUTH;
                break;
            case DIR_WEST:
                animCode = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_WEST;
                break;
            case DIR_EAST:
                animCode = MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_EAST;
                break;
            }
        } else if (((pad & ~PAD_BUTTON_B) == 0) && (playerLocation->dir != dir)) {
            animCode = MovementAction_TurnActionTowardsDir(playerLocation->dir, MOVEMENT_ACTION_WALK_ON_SPOT_FAST_NORTH);
        } else {
            animCode = PlayerAvatar_GetMovementActionAnimCode(playerAvatar, pad, pad, v10, 1, 0);
        }

        if (PlayerAvatar_IsMapObjectAnimationSet(playerAvatar) == 0) {
            if (!PlayerAvatar_IsAnimationSetOrWalkOnSpotSlow(playerAvatar)) {
                return;
            }
        }

        if (animCode != 0xff) {
            sub_02057260(playerAvatar, animCode);

            if (pad & ~PAD_BUTTON_B) {
                if (sCommPlayerManager->moveTimer[netId] == 0) {
                    sCommPlayerManager->moveTimer[netId] = sub_020581E0(moveSpeed);
                }

                if (sCommPlayerManager->moveTimer[netId] != 0) {
                    sCommPlayerManager->moveTimer[netId]--;
                }

                sub_02058644(netId);
            }
        }
    }
}

