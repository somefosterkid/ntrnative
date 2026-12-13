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
static int sub_0207AE64(void);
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
static void sub_0207A9BC(int param0, int param1, void *param2, void *param3);
static void sub_0207AA28(int param0, int param1, void *param2, void *param3);
static void sub_0207AA90(int param0, int param1, void *param2, void *param3);
static void sub_0207AB8C(int param0, int param1, void *param2, void *param3);
static void sub_0207AC18(int param0, int param1, void *param2, void *param3);
static void sub_0207ACA4(int param0, int param1, void *param2, void *param3);
static void sub_0207ADB4(int param0, int param1, void *param2, void *param3);
static void sub_0207ACB4(SysTask *param0, void *param1);
static void sub_0207AD40(SysTask *param0, void *param1);
static void sub_0207AE34(int param0, int param1, void *param2, void *param3);
static void PalPad_CreateNetworkObject(TrainerInfo *param0, PalPad *param1, PalPad *param2);

extern const CommCmdTable Unk_020F099C[12];

void sub_0207A6DC(void *param0);

void sub_0207A744(void *param0)
{
    int v0 = sizeof(Unk_020F099C) / sizeof(CommCmdTable);
    CommCmd_Init(Unk_020F099C, v0, param0);
}

int sub_0207A758(void)
{
    return 4;
}

int sub_0207A75C(void)
{
    return TrainerInfo_Size();
}

int sub_0207A764(void)
{
    return Party_SaveSize();
}

int sub_0207A76C(void)
{
    return 1000;
}

int sub_0207A774(void)
{
    return sizeof(Trainer);
}

u8 *sub_0207A778(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) {
        return (u8 *)linkBattleCommState->dto->trainerInfo[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->trainerInfo[param0];
    }
}

u8 *sub_0207A798(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) {
        return (u8 *)&linkBattleCommState->dto->trainer[param0 * 2];
    } else {
        return (u8 *)&linkBattleCommState->dto->trainer[param0];
    }
}

u8 *sub_0207A7B8(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) {
        return (u8 *)linkBattleCommState->dto->parties[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->parties[param0];
    }
}

u8 *sub_0207A7D4(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) {
        return (u8 *)linkBattleCommState->dto->chatotCries[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->chatotCries[param0];
    }
}

u8 *sub_0207A7F4(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;
    return (u8 *)&linkBattleCommState->dto->trainer[1];
}

u8 *sub_0207A7FC(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;
    return (u8 *)&linkBattleCommState->dto->trainer[3];
}

u8 *sub_0207A804(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;
    return (u8 *)linkBattleCommState->dto->parties[1];
}

u8 *sub_0207A80C(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;
    return (u8 *)linkBattleCommState->dto->parties[3];
}

u8 *sub_0207A814(int param0, void *commState, int param2)
{
    LinkBattleCommState *linkBattleCommState = commState;
    return (u8 *)linkBattleCommState->palPad[param0];
}

void sub_0207A81C(BattleSystem *battleSys, int param1, int param2, void *param3, u8 param4)
{
    int v0;
    BattleMessageInfo *info;
    u8 *v2;
    u8 *v3;
    u16 *v4;
    u16 *v5;

    info = (BattleMessageInfo *)Heap_Alloc(HEAP_ID_BATTLE, sizeof(BattleMessageInfo));
    v3 = BattleSystem_GetServerMessage(battleSys);
    v4 = BattleSystem_GetServerWriteIndex(battleSys);
    v5 = BattleSystem_GetServerEndIndex(battleSys);

    if (v4[0] + sizeof(BattleMessageInfo) + param4 + 1 > 0x1000) {
        v5[0] = v4[0];
        v4[0] = 0;
    }

    info->recipient = param1;
    info->battler = param2;
    info->size = param4;

    v2 = (u8 *)info;

    for (v0 = 0; v0 < sizeof(BattleMessageInfo); v0++) {
        v3[v4[0]] = v2[v0];
        v4[0]++;
    }

    v2 = (u8 *)param3;

    for (v0 = 0; v0 < param4; v0++) {
        v3[v4[0]] = v2[v0];
        v4[0]++;
    }

    Heap_Free(info);
}

void sub_0207A8A8(int param0, int param1, void *param2, void *param3)
{
    BattleSystem *battleSys = (BattleSystem *)param3;
    int v1;
    u8 *v2 = (u8 *)param2;
    u8 *v3 = BattleSystem_GetClientMessage(battleSys);
    u16 *v4 = BattleSystem_GetClientWriteIndex(battleSys);
    u16 *v5 = BattleSystem_GetClientEndIndex(battleSys);

    if (v4[0] + param1 + 1 > 0x1000) {
        v5[0] = v4[0];
        v4[0] = 0;
    }

    for (v1 = 0; v1 < param1; v1++) {
        v3[v4[0]] = v2[v1];
        v4[0]++;
    }
}

BOOL sub_0207A8F4(LinkBattleCommState *linkBattleCommState, u32 param1)
{
    Party *v0;

    if (CommSys_SendRingRemainingSize() != 264) {
        return 0;
    }

    if (CommTiming_IsSyncState(51) == 0) {
        return 0;
    }

    return CommSys_SendData(24, (void *)&param1, 4);
}

void sub_0207A934(int param0, int param1, void *param2, void *param3);

BOOL sub_0207A960(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207A988(LinkBattleCommState *linkBattleCommState);

void sub_0207A9BC(int param0, int param1, void *param2, void *commState);

BOOL sub_0207A9CC(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207A9F8(LinkBattleCommState *linkBattleCommState);

void sub_0207AA28(int param0, int param1, void *param2, void *commState);

BOOL sub_0207AA38(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207AA5C(LinkBattleCommState *linkBattleCommState);

void sub_0207AA90(int param0, int param1, void *param2, void *commState);

BOOL sub_0207AAA0(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207AAC8(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207AAFC(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207AB58(LinkBattleCommState *linkBattleCommState) // SEND pal pad data?!
;

void sub_0207AB8C(int param0, int param1, void *param2, void *commState);

BOOL sub_0207AB9C(LinkBattleCommState *linkBattleCommState, int param1);

BOOL sub_0207ABD0(LinkBattleCommState *linkBattleCommState, int param1, int param2);

void sub_0207AC18(int param0, int param1, void *param2, void *commState);

BOOL sub_0207AC28(LinkBattleCommState *linkBattleCommState, int param1);

BOOL sub_0207AC54(LinkBattleCommState *linkBattleCommState, int param1, int param2);

void sub_0207ACA4(int param0, int param1, void *param2, void *commState);

void sub_0207ACB4(SysTask *param0, void *param1);

void sub_0207AD40(SysTask *param0, void *param1);

void sub_0207ADB4(int param0, int param1, void *param2, void *param3);

void PalPad_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination);

void sub_0207AE34(int param0, int param1, void *param2, void *commState);

int sub_0207AE64(void);
