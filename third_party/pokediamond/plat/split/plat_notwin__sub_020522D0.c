/* UnionRoomTask_WaitForClientDisconnect: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "union_room.h"

s32 UnionRoom_SetTask(UnionRoomManager *, s32 *, s32);
s32 UnionRoom_ResetState(UnionRoomManager *);
extern s32 UnionRoomTask_WaitForRestart;

void UnionRoomTask_WaitForClientDisconnect(UnionRoomManager *manager) {
    CommSys_IsClientConnecting();
    if (CommSys_IsClientConnecting() == 0) {
        CommManager_UnionRestartSearch();
        UnionRoom_ResetState(manager);
        UnionRoom_SetStatus(UR_STATUS_NONE);
        UnionRoom_SetTask(manager, &UnionRoomTask_WaitForRestart, 2);
    }
}
