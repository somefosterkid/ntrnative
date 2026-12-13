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

static void sub_02032958(int param0, int param1, void *param2, void *param3);
static void sub_0203299C(int param0, int param1, void *param2, void *param3);
static void sub_020329C4(int param0, int param1, void *param2, void *param3);
static int sub_02032954(void);

extern const CommCmdTable Unk_020E5D64[22];

extern CommCmdManager *sCommCmdManager;

void CommCmd_Init(const CommCmdTable *cmdTable, int param1, void *param2);

void sub_020327E0(void);

void CommCmd_Callback(int param0, int cmd, int param2, void *param3);

int CommCmd_PacketSizeOf(int cmd)
{
    int v0 = 0;
    UnkFuncPtr_02032868 v1;

    if (cmd < 22) {
        v1 = Unk_020E5D64[cmd].unk_04;
    } else {
        GF_ASSERT(sCommCmdManager);

        if (sCommCmdManager == NULL) {
            sub_020363BC();
            return v0;
        }

        if (cmd > (sCommCmdManager->unk_04 + 22)) {
            sub_020363BC();
            return v0;
        }

        v1 = sCommCmdManager->cmdTable[cmd - 22].unk_04;
    }

    if (v1 != NULL) {
        v0 = v1();
    }

    return v0;
}

BOOL sub_020328D0(int cmd);

void *sub_0203290C(int cmd, int netId, int param2);

int CommPacketSizeOf_Variable(void);

int CommPacketSizeOf_Nothing(void);

int CommPacketSizeOf_NetId(void);

int sub_02032954(void);

void sub_02032958(int param0, int param1, void *param2, void *param3);

void sub_0203299C(int param0, int param1, void *param2, void *param3);

void sub_020329C4(int param0, int param1, void *param2, void *param3);
