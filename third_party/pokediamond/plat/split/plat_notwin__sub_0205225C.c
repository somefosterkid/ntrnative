/* UnionRoomTask_WaitForClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "union_room.h"

s32 UnionRoom_HasConnectedClients(void);
s32 UnionRoom_SetTask(UnionRoomManager *, s32 *, s32);
s32 UnionRoom_ResetState(UnionRoomManager *);
extern s32 UNK_021C5A70;
extern s32 UnionRoomTask_WaitForRestart;
extern s32 UnionRoomTask_WaitForClientDisconnect;

void UnionRoomTask_WaitForClient(UnionRoomManager *manager) {
    s32 temp_r0;

    temp_r0 = manager->timer;
    if (temp_r0 > 0) {
        manager->timer = temp_r0 - 1;
        return;
    }
    UNK_021C5A70 += 1;
    if ((CommSys_IsClientConnecting() != 0) && (UnionRoom_HasConnectedClients() == 1)) {
        CommInfo_SendPlayerInfo();
        CommManager_SetErrorHandling(1, 1);
        UnionRoom_SetStatus(UR_STATUS_UNK_11);
        UnionRoom_SetTask(manager, &UnionRoomTask_WaitForClientDisconnect, 0);
    }
    if (CommManager_IsConnectUnionServer() == 0) {
        CommManager_UnionRestartSearch();
        UnionRoom_ResetState(manager);
        UnionRoom_SetStatus(UR_STATUS_NONE);
        UnionRoom_SetTask(manager, &UnionRoomTask_WaitForRestart, 2);
    }
}
