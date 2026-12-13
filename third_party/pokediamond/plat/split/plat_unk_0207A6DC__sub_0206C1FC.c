#include "unk_0207A6DC.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/comm_cmd_table.h"
#include "struct_defs/link_battle_comm_state.h"
#include "struct_defs/struct_0207ACB4.h"
#include "struct_defs/struct_0207AD40.h"
#include "struct_defs/trainer.h"

#include "battle/battle_controller.h"
#include "battle/battle_system.h"
#include "battle/message_defs.h"

#include "charcode_util.h"
#include "chatot_cry.h"
#include "communication_system.h"
#include "heap.h"
#include "pal_pad.h"
#include "party.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "trainer_info.h"
#include "unk_0202F1D4.h"
#include "unk_02032798.h"
#include "unk_020363E8.h"

void sub_0207A81C(BattleSystem *battleSys, int param1, int param2, void *param3, u8 param4);
BOOL sub_0207A8F4(LinkBattleCommState *linkBattleCommState, u32 param1);
BOOL sub_0207A960(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207A988(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207A9CC(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207A9F8(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AA38(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AA5C(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AAA0(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AAC8(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AB9C(LinkBattleCommState *linkBattleCommState, int param1);
BOOL sub_0207ABD0(LinkBattleCommState *linkBattleCommState, int param1, int param2);
BOOL sub_0207AC28(LinkBattleCommState *linkBattleCommState, int param1);
BOOL sub_0207AC54(LinkBattleCommState *linkBattleCommState, int param1, int param2);
void sub_0207A744(void *param0);
BOOL sub_0207AB58(LinkBattleCommState *linkBattleCommState);
BOOL sub_0207AAFC(LinkBattleCommState *linkBattleCommState);
int sub_0207A758(void);
int sub_0207A75C(void);
int sub_0207A764(void);
int sub_0207A76C(void);
int sub_0207A774(void);
int sub_0207AE64(void);
u8 *sub_0207A778(int param0, void *param1, int param2);
u8 *sub_0207A798(int param0, void *param1, int param2);
u8 *sub_0207A7B8(int param0, void *param1, int param2);
u8 *sub_0207A7D4(int param0, void *param1, int param2);
u8 *sub_0207A7F4(int param0, void *param1, int param2);
u8 *sub_0207A7FC(int param0, void *param1, int param2);
u8 *sub_0207A804(int param0, void *param1, int param2);
u8 *sub_0207A80C(int param0, void *param1, int param2);
u8 *sub_0207A814(int param0, void *param1, int param2);
void sub_0207A8A8(int param0, int param1, void *param2, void *param3);
void sub_0207A934(int param0, int param1, void *param2, void *param3);
void sub_0207A9BC(int param0, int param1, void *param2, void *param3);
void sub_0207AA28(int param0, int param1, void *param2, void *param3);
void sub_0207AA90(int param0, int param1, void *param2, void *param3);
void sub_0207AB8C(int param0, int param1, void *param2, void *param3);
void sub_0207AC18(int param0, int param1, void *param2, void *param3);
void sub_0207ACA4(int param0, int param1, void *param2, void *param3);
void sub_0207ADB4(int param0, int param1, void *param2, void *param3);
void sub_0207ACB4(SysTask *param0, void *param1);
void sub_0207AD40(SysTask *param0, void *param1);
void sub_0207AE34(int param0, int param1, void *param2, void *param3);
void PalPad_CreateNetworkObject(TrainerInfo *param0, PalPad *param1, PalPad *param2);

extern const CommCmdTable Unk_020F099C[12];

void sub_0207A6DC(void *param0);

void sub_0207A744(void *param0);

int sub_0207A758(void);

int sub_0207A75C(void);

int sub_0207A764(void);

int sub_0207A76C(void);

int sub_0207A774(void);

u8 *sub_0207A778(int param0, void *commState, int param2);

u8 *sub_0207A798(int param0, void *commState, int param2);

u8 *sub_0207A7B8(int param0, void *commState, int param2);

u8 *sub_0207A7D4(int param0, void *commState, int param2);

u8 *sub_0207A7F4(int param0, void *commState, int param2);

u8 *sub_0207A7FC(int param0, void *commState, int param2);

u8 *sub_0207A804(int param0, void *commState, int param2);

u8 *sub_0207A80C(int param0, void *commState, int param2);

u8 *sub_0207A814(int param0, void *commState, int param2);

void sub_0207A81C(BattleSystem *battleSys, int param1, int param2, void *param3, u8 param4);

void sub_0207A8A8(int param0, int param1, void *param2, void *param3);

BOOL sub_0207A8F4(LinkBattleCommState *linkBattleCommState, u32 param1);

void sub_0207A934(int param0, int param1, void *param2, void *param3);

BOOL sub_0207A960(LinkBattleCommState *linkBattleCommState)
{
    TrainerInfo *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (TrainerInfo *)&linkBattleCommState->sendBuffer[0];
    TrainerInfo_Copy(linkBattleCommState->dto->trainerInfo[0], v0);

    return 1;
}

BOOL sub_0207A988(LinkBattleCommState *linkBattleCommState)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(52) == 0) {
        return 0;
    }

    return CommSys_SendDataHuge(25, (void *)&linkBattleCommState->sendBuffer[0], TrainerInfo_Size());
}

void sub_0207A9BC(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}

BOOL sub_0207A9CC(LinkBattleCommState *linkBattleCommState)
{
    Trainer *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (Trainer *)&linkBattleCommState->sendBuffer[0];
    *v0 = linkBattleCommState->dto->trainer[0];

    return 1;
}

BOOL sub_0207A9F8(LinkBattleCommState *linkBattleCommState)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(53) == 0) {
        return 0;
    }

    return CommSys_SendDataHuge(26, (void *)&linkBattleCommState->sendBuffer[0], sizeof(Trainer));
}

void sub_0207AA28(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}

BOOL sub_0207AA38(LinkBattleCommState *linkBattleCommState)
{
    Party *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (Party *)&linkBattleCommState->sendBuffer[0];
    Party_Copy(linkBattleCommState->dto->parties[0], v0);

    return 1;
}

BOOL sub_0207AA5C(LinkBattleCommState *linkBattleCommState)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(54) == 0) {
        return 0;
    }

    return CommSys_SendDataHuge(27, (void *)&linkBattleCommState->sendBuffer[0], Party_SaveSize());
}

void sub_0207AA90(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;

    linkBattleCommState->recvCount++;
}

BOOL sub_0207AAA0(LinkBattleCommState *linkBattleCommState)
{
    ChatotCry *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (ChatotCry *)&linkBattleCommState->sendBuffer[0];
    ChatotCry_Copy(v0, linkBattleCommState->dto->chatotCries[0]);

    return 1;
}

BOOL sub_0207AAC8(LinkBattleCommState *linkBattleCommState)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(55) == 0) {
        return 0;
    }

    return CommSys_SendDataHuge(28, (void *)&linkBattleCommState->sendBuffer[0], 1000);
}

BOOL sub_0207AAFC(LinkBattleCommState *linkBattleCommState)
{
    PalPad *v0;
    TrainerInfo *v1;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (PalPad *)&linkBattleCommState->sendBuffer[0];

    if (linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) {
        v1 = linkBattleCommState->dto->trainerInfo[CommSys_CurNetId() * 2];
    } else {
        v1 = linkBattleCommState->dto->trainerInfo[CommSys_CurNetId()];
    }

    PalPad_CreateNetworkObject(v1, linkBattleCommState->dto->palPad, (PalPad *)linkBattleCommState->sendBuffer);

    {
        int v2;

        for (v2 = 0; v2 < 4; v2++) { // 4 pal pads
            linkBattleCommState->palPad[v2] = Heap_Alloc(HEAP_ID_BATTLE, 136);
        }
    }

    return 1;
}

BOOL sub_0207AB58(LinkBattleCommState *linkBattleCommState) // SEND pal pad data?!
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(56) == 0) {
        return 0;
    }

    return CommSys_SendDataHuge(33, (void *)linkBattleCommState->sendBuffer, 1000);
}

void sub_0207AB8C(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}

BOOL sub_0207AB9C(LinkBattleCommState *linkBattleCommState, int param1)
{
    Trainer *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (Trainer *)&linkBattleCommState->sendBuffer[0];
    *v0 = linkBattleCommState->dto->trainer[param1];

    return 1;
}

BOOL sub_0207ABD0(LinkBattleCommState *linkBattleCommState, int param1, int param2)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(param2) == 0) {
        return 0;
    }

    if (param1 == 1) {
        return CommSys_SendDataHuge(29, (void *)&linkBattleCommState->sendBuffer[0], sizeof(Trainer));
    } else {
        return CommSys_SendDataHuge(30, (void *)&linkBattleCommState->sendBuffer[0], sizeof(Trainer));
    }
}

void sub_0207AC18(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}

BOOL sub_0207AC28(LinkBattleCommState *linkBattleCommState, int param1)
{
    Party *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    v0 = (Party *)&linkBattleCommState->sendBuffer[0];
    Party_Copy(linkBattleCommState->dto->parties[param1], v0);

    return 1;
}

BOOL sub_0207AC54(LinkBattleCommState *linkBattleCommState, int param1, int param2)
{
    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(param2) == 0) {
        return 0;
    }

    if (param1 == 1) {
        return CommSys_SendDataHuge(31, (void *)&linkBattleCommState->sendBuffer[0], Party_SaveSize());
    } else {
        return CommSys_SendDataHuge(32, (void *)&linkBattleCommState->sendBuffer[0], Party_SaveSize());
    }
}

void sub_0207ACA4(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}

void sub_0207ACB4(SysTask *param0, void *param1)
{
    UnkStruct_0207ACB4 *v0 = (UnkStruct_0207ACB4 *)param1;
    u8 *v1;
    u16 *v2;
    u16 *v3;
    u16 *v4;
    int v5;

    v1 = BattleSystem_GetServerMessage(v0->battleSys);
    v2 = BattleSystem_GetServerReadIndex(v0->battleSys);
    v3 = BattleSystem_GetServerWriteIndex(v0->battleSys);
    v4 = BattleSystem_GetServerEndIndex(v0->battleSys);

    switch (v0->unk_04) {
    case 0:
        if (CommSys_SendRingRemainingSize() != 264) {
            break;
        }

        if (v2[0] == v3[0]) {
            break;
        }

        if (v2[0] == v4[0]) {
            v2[0] = 0;
            v4[0] = 0;
        }

        v5 = sizeof(BattleMessageInfo) + (v1[v2[0] + 2] | (v1[v2[0] + 3] << 8));

        if (CommSys_SendData(23, (void *)&v1[v2[0]], v5) == 1) {
            v2[0] += v5;
        }
        break;
    default:
    case 255:
        Heap_Free(param1);
        SysTask_Done(param0);
        break;
    }
}

void sub_0207AD40(SysTask *param0, void *param1);

void sub_0207ADB4(int param0, int param1, void *param2, void *param3);

void PalPad_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination);

void sub_0207AE34(int param0, int param1, void *param2, void *commState);

int sub_0207AE64(void);
