/* BattleMain_AssignRecordingRoles: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"
#include "field_battle_data_transfer.h"
#include "struct_defs/battle_system.h"

void BattleMain_AssignRecordingRoles(BattleSystem *battleSys, FieldBattleDTO *dto)
{
    int i, j, temp;
    int netIDs[4];
    int versions[4];

    for (i = 0; i < 4; i++) {
        netIDs[i] = i;
        versions[i] = dto->systemVersion[i];
    }

    int netID = CommSys_CurNetId();
    int connectedCount = CommSys_ConnectedCount();

    for (i = 0; i < connectedCount - 1; i++) {
        for (j = i + 1; j < connectedCount; j++) {
            if (versions[i] < versions[j]) {
                temp = netIDs[i];
                netIDs[i] = netIDs[j];
                netIDs[j] = temp;
                temp = versions[i];
                versions[i] = versions[j];
                versions[j] = temp;
            }
        }
    }

    if (netIDs[0] == netID) {
        battleSys->battleInitialized = 1;
    }
}
