#include "unk_02032798.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"

#include "functypes/funcptr_02032868.h"
#include "functypes/funcptr_0203290C.h"
#include "functypes/funcptr_020F8E60.h"

#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "heap.h"
#include "unk_020363E8.h"

typedef struct {
    const CommCmdTable *cmdTable;
    int unk_04;
    void *unk_08;
    u8 unk_0C[8];
    u8 unk_14;
} CommCmdManager;

void sub_02032958(int param0, int param1, void *param2, void *param3);
void sub_0203299C(int param0, int param1, void *param2, void *param3);
void sub_020329C4(int param0, int param1, void *param2, void *param3);
int sub_02032954(void);

extern const CommCmdTable Unk_020E5D64[22];

extern CommCmdManager *sCommCmdManager;

void CommCmd_Init(const CommCmdTable *cmdTable, int param1, void *param2);

void sub_020327E0(void);

void CommCmd_Callback(int param0, int cmd, int param2, void *param3);

int CommCmd_PacketSizeOf(int cmd);

BOOL sub_020328D0(int cmd)
{
    if (cmd < 22) {
        return Unk_020E5D64[cmd].unk_08 != NULL;
    }

    return sCommCmdManager->cmdTable[cmd - 22].unk_08 != NULL;
}

void *sub_0203290C(int cmd, int netId, int param2)
{
    UnkFuncPtr_0203290C v0;

    if (cmd < 22) {
        v0 = Unk_020E5D64[cmd].unk_08;
        return v0(netId, NULL, param2);
    } else {
        v0 = sCommCmdManager->cmdTable[cmd - 22].unk_08;
        return v0(netId, sCommCmdManager->unk_08, param2);
    }

    return NULL;
}

int CommPacketSizeOf_Variable(void)
{
    return PACKET_SIZE_VARIABLE;
}

int CommPacketSizeOf_Nothing(void)
{
    return 0;
}

int CommPacketSizeOf_NetId(void)
{
    return 1;
}

int sub_02032954(void)
{
    return 2;
}

void sub_02032958(int param0, int param1, void *param2, void *param3)
{
    u8 *v0 = param2;
    int v1;

    if (CommSys_CurNetId() != 0) {
        return;
    }

    sCommCmdManager->unk_0C[param0] = 1;

    for (v1 = 0; v1 < (7 + 1); v1++) {
        if (!CommSys_IsPlayerConnected(v1)) {
            continue;
        }

        if (!sCommCmdManager->unk_0C[v1]) {
            return;
        }
    }

    CommSys_SendDataServer(14, NULL, 0);
}

void sub_0203299C(int param0, int param1, void *param2, void *param3)
{
    u8 *v0 = param2;
    int v1;

    sCommCmdManager->cmdTable = NULL;
    sCommCmdManager->unk_04 = 0;
    sCommCmdManager->unk_08 = NULL;
    sCommCmdManager->unk_14 = 1;

    CommSys_SendDataFixedSize(15, param2);
}

void sub_020329C4(int param0, int param1, void *param2, void *param3)
{
    u8 *v0 = param2;
    int v1;

    if (CommSys_CurNetId() != 0) {
        return;
    }

    sCommCmdManager->unk_0C[param0] = 0;
}
