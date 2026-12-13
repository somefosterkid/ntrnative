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

BOOL CommPlayerMan_Init(void *dest, FieldSystem *fieldSystem, BOOL isUnderground);

void CommPlayerMan_Disable(void);

void CommPlayerMan_Restart(void);

void CommPlayerMan_Delete(BOOL deletePlayerData);

void CommPlayerMan_Reinit(void);

void CommPlayerMan_Stop(void);

void CommPlayer_InitPersonal(void);

void CommPlayer_CopyPersonal(int netJd);

void CommPlayer_SendXZPos(BOOL param0, int x, int z);

void CommPlayer_SendPos(BOOL param0);

void CommPlayer_SendPosServer(BOOL param0);

void CommPlayer_SendPosNetId(int netId, const CommPlayerLocation *playerLocation);

void CommPlayer_SendDataTask(void *data);

void sub_02057C2C(void *data);

u32 CommPlayer_Size(void);

void CommPlayer_Add(u8 netId);

void CommPlayer_Destroy(u8 netId, BOOL param1, BOOL param2);

void CommPlayer_SendMoveSpeed();

void Task_CommPlayerManagerRun(SysTask *task, void *data);

void sub_02057EF8(void *unused);

BOOL CommPlayerMan_IsFieldSystemActive(void);

void sub_02057FC4(BOOL param0);

void sub_02057FF0(BOOL param0);

void sub_02058018(int netId, int param1, void *param2, void *unused);

void sub_0205805C(FieldSystem *fieldSystem, BOOL param1);

int CommPlayer_Direction(u16 unused, u16 keys);

BOOL CommPlayer_CheckNPCCollision(int x, int z);

BOOL CommPlayer_CheckCollision(int x, int z, int netIdTarget);

int CommPlayerMan_GetSlideMovementSpeed(int slideTilesLeft, int unused);

int sub_020581E0(int param0);

void CommPlayer_Move(SysTask *unused0, void *unused1)
{
    u16 keys;
    int dir, x, z, netId, v6;
    CommPlayerLocation *playerLocation;
    PlayerStatus *playerStatus = NULL;

    for (netId = 0; netId < MAX_CONNECTED_PLAYERS; netId++) {
        if (sCommPlayerManager->isActive[netId] && sCommPlayerManager->movementEnabled[netId] && sCommPlayerManager->movementEnabled2[netId]) {
            playerLocation = &sCommPlayerManager->playerLocationServer[netId];

            if (sCommPlayerManager->playerStatuses) {
                playerStatus = UndergroundPlayerStatuses_GetPlayerStatus(sCommPlayerManager->playerStatuses, netId);
            }

            if (sCommPlayerManager->isUnderground) {
                if (SecretBases_IsPlayerMidBaseTransition(netId)) {
                    continue;
                }
            }

            if (sCommPlayerManager->moveTimerServer[netId] != 0) {
                sCommPlayerManager->moveTimerServer[netId]--;
            }

            if (sCommPlayerManager->moveTimerServer[netId] == 0) {
                if (sCommPlayerManager->isUnderground) {
                    if (Traps_CheckPlayerSteppedOnTrap(netId)) {
                        continue;
                    }

                    if (!UndergroundPlayer_IsAffectedByTrap(netId)) {
                        if (SecretBases_CheckPlayerTriggeredTool(netId)) {
                            continue;
                        }
                    }
                }
            }

            if (playerStatus) {
                if (!UndergroundPlayerStatus_CanMove(playerStatus)) {
                    continue;
                }
            }

            if (!sCommPlayerManager->unk_F2[netId]) {
                keys = sub_02035E84(netId);
            } else {
                keys = 0;
            }

            playerLocation->moveSpeed = CommSys_RecvSpeed(netId);

            if (sCommPlayerManager->moveTimerServer[netId] != 0) {
                continue;
            }

            v6 = CommPlayerMan_GetSlideMovementSpeed(sCommPlayerManager->slideTilesLeft[netId], sCommPlayerManager->hurlTrapTriggered[netId]);

            if (CommPlayer_MoveSlide(netId, v6)) {
                sCommPlayerManager->moveTimerServer[netId] = v6;
                sCommPlayerManager->movementChanged[netId] = TRUE;
                continue;
            }

            if (playerLocation->collisionFlag == 1) {
                sCommPlayerManager->movementChanged[netId] = TRUE;
            }

            playerLocation->collisionFlag = 0;

            if (sCommPlayerManager->holeMovementsLeft[netId] == 2) {
                u8 data = netId;

                sCommPlayerManager->holeMovementsLeft[netId] = 1;
                CommSys_SendDataFixedSizeServer(40, &data);
                continue;
            }

            dir = CommPlayer_Direction(keys, keys);
            x = CommPlayer_GetXInFrontOfPlayerServer(netId);
            z = CommPlayer_GetZInFrontOfPlayerServer(netId);

            if ((x != 0xffff) && (z != 0xffff) && (dir != -1)) {
                if (playerLocation->dir != dir) {
                    playerLocation->dir = dir;
                    sCommPlayerManager->moveTimerServer[netId] = 4;
                    sCommPlayerManager->movementChanged[netId] = 1;

                    if (sCommPlayerManager->holeMovementsLeft[netId] > 2) {
                        sCommPlayerManager->holeMovementsLeft[netId]--;
                        continue;
                    }
                } else if (sCommPlayerManager->holeMovementsLeft[netId] != 0) {
                    continue;
                } else if (sCommPlayerManager->isUnderground && (SecretBases_CheckForEnterExit(netId, x, z) == 1)) {
                    continue;
                } else if (CommPlayer_CheckCollision(x, z, netId)) {
                    playerLocation->collisionFlag = 1;
                    sCommPlayerManager->movementChanged[netId] = 1;
                    sCommPlayerManager->moveTimerServer[netId] = 4;
                } else {
                    sCommPlayerManager->movementChanged[netId] = 1;
                    playerLocation->x = x;
                    playerLocation->z = z;
                    playerLocation->dir = dir;

                    sCommPlayerManager->moveTimerServer[netId] = sub_020581E0(playerLocation->moveSpeed);

                    if (sCommPlayerManager->alteredMovementStepsLeft[netId] != 0) {
                        sCommPlayerManager->alteredMovementStepsLeft[netId]--;

                        if (sCommPlayerManager->alteredMovementStepsLeft[netId] == 0) {
                            u8 v10 = 1;
                            Traps_EscapeTrapServer(netId, 1, &v10, NULL);
                        }
                    }
                }
            }
        }
    }
}

void CommPlayer_RecvLocation(int netId, int unused0, void *src, void *unused1)
{
    u8 *buffer = (u8 *)src;
    CommPlayerLocation *playerLocation;

    if (sCommPlayerManager == NULL) {
        return;
    }

    playerLocation = &sCommPlayerManager->playerLocationServer[netId];

    if (buffer[4] & 0x80) {
        sCommPlayerManager->sendAllPos = TRUE;
        return;
    }

    if (playerLocation->dir == -1) {
        int netId;

        for (netId = 0; netId < MAX_CONNECTED_PLAYERS; netId++) {
            sCommPlayerManager->movementChanged[netId] = 1;
        }
    }

    playerLocation->x = 0;
    playerLocation->z = 0;
    playerLocation->x += ((u32)buffer[0]) & 0xff;
    playerLocation->x += ((u32)buffer[1] << 8) & 0xff00;
    playerLocation->z += ((u32)buffer[2]) & 0xff;
    playerLocation->z += ((u32)buffer[3] << 8) & 0xff00;
    playerLocation->dir = buffer[4] & 0xf;

    sCommPlayerManager->isActive[netId] = 1;
    sCommPlayerManager->movementChanged[netId] = 1;

    if (TerrainCollisionManager_CheckCollision(sCommPlayerManager->fieldSystem, playerLocation->x, playerLocation->z)) {
        GF_ASSERT(FALSE);
    }
}

void CommPlayer_RecvDelete(int unused0, int unused1, void *src, void *unused2)
{
    u8 *buffer = (u8 *)src;
    u8 netId = buffer[0];

    if (sCommPlayerManager == NULL) {
        return;
    }

    if (netId == CommSys_CurNetId()) {
        return;
    }

    if (sCommPlayerManager->isUnderground) {
        UndergroundMan_SetPlayerLeft(netId);

        if (!sCommPlayerManager->isDisabled) {
            ov5_021F5634(sCommPlayerManager->fieldSystem, sCommPlayerManager->playerLocation[netId].x, 0, sCommPlayerManager->playerLocation[netId].z);
        }
    }

    CommPlayer_Destroy(netId, 0, 0);
    CommInfo_InitPlayer(netId);
}

int CommPacketSizeOf_RecvLocation(void)
{
    return COMM_PACKET_SIZE_LOCATION;
}

void CommPlayer_RecvLocationAndInit(int netId, int size, void *src, void *unused);

void sub_02058644(int netId);

BOOL CommPlayer_SlideAnimation(int netId, int param1, int unused, int animSpeed);

void CommPlayer_MoveClient(int netId);

BOOL CommPlayer_MoveSlide(int netId, int speed);

void CommPlayer_StartSlide(int netId, int dir, BOOL isHurlTrap);

void CommPlayer_StopSlide(int netId);

void CommPlayer_EndCurrentSlide(int netId);

void CommPlayer_StartSlideAnimation(int netId, int dir, BOOL unused);

void CommPlayer_StopSlideAnimation(int netId);

int CommPacketSizeOf_RecvLocationAndInit(void);

BOOL sub_02058C40(void);

BOOL CommPlayer_IsActive(int netId);

int CommPlayer_GetXIfActive(int netId);

int CommPlayer_GetZIfActive(int netId);

int CommPlayer_GetX(int netId);

int CommPlayer_GetZ(int netId);

int CommPlayer_GetXInFrontOfPlayer(int netId);

int CommPlayer_GetZInFrontOfPlayer(int netId);

int CommPlayer_GetXServerIfActive(int netId);

int CommPlayer_GetZServerIfActive(int netId);

int CommPlayer_GetXServer(int netId);

int CommPlayer_GetZServer(int netId);

int CommPlayer_GetXInFrontOfPlayerServer(int netId);

int CommPlayer_GetZInFrontOfPlayerServer(int netId);

int CommPlayer_Dir(int netId);

int CommPlayer_DirServer(int netId);

void CommPlayer_LookTowardsServer(int netIdTarget, int netIdSet);

void CommPlayer_LookTowards(int netIdTarget, int netIdSet);

int CommPlayerMan_GetLinkNetIDAtLocation(int xPos, int zPos);

void CommPlayerMan_SetMovementEnabled(int netId, BOOL movementEnabled);

BOOL CommPlayerMan_IsMovementEnabled(int netId);

BOOL sub_020590C4(void);

void sub_02059180(int netId, int unused0, void *src, void *unused3);

extern UnkStruct_020590C4 Unk_02100B6C[2];

extern UnkStruct_020590C4 Unk_02100B74[4];

void sub_020591A8(void);

void CommPlayer_SetBattleDir(void);

BOOL sub_0205928C(void);

int CommPlayer_GetOppositeDir(int dir);

void CommPlayerMan_SetPlayerAlteredMovement(int netId, int duration);

void CommPlayerMan_EndPlayerAlteredMovement(int netId);

// actual amount of actions required to escape hole is movementsToEscape - 2
void CommPlayerMan_PutPlayerInHole(int netId, int movementsToEscape);

void CommPlayerMan_RemovePlayerFromHole(int netId);

int CommPlayer_GetMovementTimer(int netId);

int CommPlayer_GetMovementTimerServer(int netId);

void CommPlayer_SetDir(int dir);

void CommPlayer_SetDirClient(int netId, int dir);

int CommPlayer_DirClient(int netId);

void CommPlayerMan_PauseFieldSystemWithContextBit(int contextBit);

void CommPlayerMan_ResumeFieldSystemWithContextBit(int contextBit);

void CommPlayerMan_ClearPauseContextBits(void);

void CommPlayerMan_PauseFieldSystem(void);

void CommPlayerMan_ResumeFieldSystem(void);

void sub_02059524(void);

void sub_02059570(void);

void CommPlayerMan_ForcePos(void);

void CommPlayerMan_ForceDir(void);

void sub_02059638(BOOL param0);
