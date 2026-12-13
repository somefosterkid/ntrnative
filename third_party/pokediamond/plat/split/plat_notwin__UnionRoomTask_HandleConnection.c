/* UnionRoomTask_HandleConnection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "struct_defs/union_room_game_info.h"
#include "union_room.h"
#include "unk_02095E98.h"

#include "struct_defs/union_room_game_info.h"
static struct {
    int unk_00;
    UnionRoomGameInfo *gameInfo;
} sUnionRoomData;
void UnionRoom_SetTask(UnionRoomManager *manager, UnionRoomTask task, int timer);
void UnionRoomTask_WaitForClient(UnionRoomManager *manager);
void UnionRoomTask_WaitForConnectSuccess(UnionRoomManager *manager);
void UnionRoomTask_HandleConnection(UnionRoomManager *manager);

void UnionRoomTask_HandleConnection(UnionRoomManager *manager)
{
    if (CommManager_IsConnectUnionServer()) {
        sUnionRoomData.unk_00 = 0;
        UnionRoom_SetTask(manager, UnionRoomTask_WaitForClient, 0);
        return;
    }

    if (manager->pendingConnection != UR_PENDING_CONNECTION_NONE) {
        manager->unused_28 = 2;

        if (manager->pendingConnection == UR_PENDING_CONNECTION_UNION) {
            if (manager->peerActivity == UR_ACTIVITY_MIX_RECORDS) {
                CommManager_StartMixRecordsClient(manager->connectionID);
            } else {
                CommManager_ConnectUnion(manager->connectionID);
            }
        } else if (manager->pendingConnection == UR_PENDING_CONNECTION_DRAW) {
            sub_02095E98(NULL);
            CommManager_StartDrawClient(manager->connectionID);
        }

        UnionRoom_SetTask(manager, UnionRoomTask_WaitForConnectSuccess, 12);
    }
}
