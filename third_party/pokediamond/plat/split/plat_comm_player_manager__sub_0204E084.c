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

void CommPlayer_Move(SysTask *unused0, void *unused1);

void CommPlayer_RecvLocation(int netId, int unused0, void *src, void *unused1);

void CommPlayer_RecvDelete(int unused0, int unused1, void *src, void *unused2);

int CommPacketSizeOf_RecvLocation(void);

void CommPlayer_RecvLocationAndInit(int netId, int size, void *src, void *unused);

void sub_02058644(int netId);

BOOL CommPlayer_SlideAnimation(int netId, int param1, int unused, int animSpeed);

void CommPlayer_MoveClient(int netId);

BOOL CommPlayer_MoveSlide(int netId, int speed)
{
    // int x, z;
    CommPlayerLocation *playerLocation;

    if (sCommPlayerManager->slideTilesLeft[netId] == 0) {
        return FALSE;
    }

    if (sCommPlayerManager->slideTilesLeft[netId] == 0xff) {
        return TRUE;
    }

    sCommPlayerManager->slideTilesLeft[netId]--;

    // unreachable, only called with 2, 4, or 8
    if (speed == 1) {
        return TRUE;
    }

    int x = CommPlayer_GetXServerIfActive(netId);
    int z = CommPlayer_GetZServerIfActive(netId);
    x += MapObject_GetDxFromDir(sCommPlayerManager->slideDir[netId]);
    z += MapObject_GetDzFromDir(sCommPlayerManager->slideDir[netId]);

    if (sCommPlayerManager->slideTilesLeft[netId] != 0) {
        if (CommPlayer_CheckCollision(x, z, netId)) {
            sCommPlayerManager->slideTilesLeft[netId] = 1;
        }
    }

    if (sCommPlayerManager->slideTilesLeft[netId] == 1) {
        return TRUE;
    } else if (sCommPlayerManager->slideTilesLeft[netId] == 0) {
        u8 data = 1;

        Traps_EscapeTrapServer(netId, 1, &data, NULL);
        return TRUE;
    }

    playerLocation = &sCommPlayerManager->playerLocationServer[netId];
    playerLocation->x = x;
    playerLocation->z = z;

    switch (speed) {
    case 2:
        playerLocation->moveSpeed = 0;
        break;
    case 4:
        playerLocation->moveSpeed = 1;
        break;
    case 8:
        playerLocation->moveSpeed = 2;
        break;
    }

    return TRUE;
}

void CommPlayer_StartSlide(int netId, int dir, BOOL isHurlTrap)
{
    CommPlayerLocation *playerLocation = &sCommPlayerManager->playerLocationServer[netId];

    playerLocation->dir = CommPlayer_GetOppositeDir(dir);
    sCommPlayerManager->slideDir[netId] = dir;

    if (isHurlTrap) {
        sCommPlayerManager->hurlTrapTriggered[netId] = TRUE;
        sCommPlayerManager->slideTilesLeft[netId] = 45;
    } else {
        sCommPlayerManager->hurlTrapTriggered[netId] = FALSE;
        sCommPlayerManager->slideTilesLeft[netId] = 27;
    }

    sCommPlayerManager->movementChanged[netId] = TRUE;
}

void CommPlayer_StopSlide(int netId)
{
    sCommPlayerManager->slideTilesLeft[netId] = 0;
}

void CommPlayer_EndCurrentSlide(int netId)
{
    sCommPlayerManager->slideTilesLeft[netId] = 0xff;
}

void CommPlayer_StartSlideAnimation(int netId, int dir, BOOL unused)
{
    if (sCommPlayerManager->playerAvatar[netId] == NULL) {
        return;
    }

    MapObject *obj = PlayerAvatar_GetMapObject(sCommPlayerManager->playerAvatar[netId]);

    MapObject_SetStatusFlagOn(obj, MAP_OBJ_STATUS_LOCK_DIR);
    MapObject_SetStatusFlagOn(obj, MAP_OBJ_STATUS_PAUSE_ANIMATION);

    sCommPlayerManager->slideAnimationDir[netId] = dir;
}

void CommPlayer_StopSlideAnimation(int netId)
{
    if (sCommPlayerManager->playerAvatar[netId] == NULL) {
        return;
    }

    if (sCommPlayerManager->slideAnimationDir[netId] != DIR_NONE) {
        MapObject *obj = PlayerAvatar_GetMapObject(sCommPlayerManager->playerAvatar[netId]);

        sub_020656AC(obj);
        MapObject_SetStatusFlagOff(obj, MAP_OBJ_STATUS_LOCK_DIR);
        MapObject_SetStatusFlagOff(obj, MAP_OBJ_STATUS_PAUSE_ANIMATION);

        sCommPlayerManager->slideAnimationDir[netId] = DIR_NONE;
    }
}

int CommPacketSizeOf_RecvLocationAndInit(void)
{
    return COMM_PACKET_SIZE_POS_NETID;
}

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
