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

const CommCmdTable Unk_020E5D64[] = {
    { NULL, CommPacketSizeOf_Nothing, NULL },
    { NULL, CommPacketSizeOf_Nothing, NULL },
    { sub_0203619C, CommPacketSizeOf_Nothing, NULL },
    { CommInfo_RecvPlayerData, CommPlayerInfo_Size, NULL },
    { CommInfo_RecvPlayerDataArray, CommPlayerInfo_Size, NULL },
    { CommInfo_FinishReading, CommPacketSizeOf_Nothing, NULL },
    { CommManager_ValidateConfirmationMessage, CommManager_ConfirmationMessage_sizeof, NULL },
    { CommManager_ValidateConfirmationResponseMessage, CommManager_ConfirmationMessage_sizeof, NULL },
    { NULL, NULL, NULL },
    { NULL, NULL, NULL },
    { sub_02036008, CommPacketSizeOf_NetId, NULL },
    { sub_02036030, CommPacketSizeOf_NetId, NULL },
    { sub_02036058, CommPacketSizeOf_NetId, NULL },
    { sub_02032958, CommPacketSizeOf_Nothing, NULL },
    { sub_0203299C, CommPacketSizeOf_Nothing, NULL },
    { sub_020329C4, CommPacketSizeOf_Nothing, NULL },
    { CommCmd_16, CommPacketSizeOf_NetId, NULL },
    { CommCmd_17, CommPacketSizeOf_NetId, NULL },
    { CommCmd_18, sub_02032954, NULL },
    { sub_02036574, sub_02036590, NULL },
    { sub_02036670, CommTool_TempDataSize, NULL },
    { CommManager_DisconnectWifi, CommPacketSizeOf_Nothing, NULL }
};

extern CommCmdManager *sCommCmdManager;

void CommCmd_Init(const CommCmdTable *cmdTable, int param1, void *param2);

void sub_020327E0(void);

void CommCmd_Callback(int param0, int cmd, int param2, void *param3);

int CommCmd_PacketSizeOf(int cmd);

BOOL sub_020328D0(int cmd);

void *sub_0203290C(int cmd, int netId, int param2);

int CommPacketSizeOf_Variable(void);

int CommPacketSizeOf_Nothing(void);

int CommPacketSizeOf_NetId(void);

int sub_02032954(void);

void sub_02032958(int param0, int param1, void *param2, void *param3);

void sub_0203299C(int param0, int param1, void *param2, void *param3);

void sub_020329C4(int param0, int param1, void *param2, void *param3);
