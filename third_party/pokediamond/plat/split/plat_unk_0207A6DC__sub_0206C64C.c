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
static int sub_0207A758(void);
static int sub_0207A75C(void);
static int sub_0207A764(void);
static int sub_0207A76C(void);
static int sub_0207A774(void);
int sub_0207AE64(void);
static u8 *sub_0207A778(int param0, void *param1, int param2);
static u8 *sub_0207A798(int param0, void *param1, int param2);
static u8 *sub_0207A7B8(int param0, void *param1, int param2);
static u8 *sub_0207A7D4(int param0, void *param1, int param2);
static u8 *sub_0207A7F4(int param0, void *param1, int param2);
static u8 *sub_0207A7FC(int param0, void *param1, int param2);
static u8 *sub_0207A804(int param0, void *param1, int param2);
static u8 *sub_0207A80C(int param0, void *param1, int param2);
static u8 *sub_0207A814(int param0, void *param1, int param2);
static void sub_0207A8A8(int param0, int param1, void *param2, void *param3);
static void sub_0207A934(int param0, int param1, void *param2, void *param3);
static void sub_0207A9BC(int param0, int param1, void *param2, void *param3);
static void sub_0207AA28(int param0, int param1, void *param2, void *param3);
static void sub_0207AA90(int param0, int param1, void *param2, void *param3);
static void sub_0207AB8C(int param0, int param1, void *param2, void *param3);
static void sub_0207AC18(int param0, int param1, void *param2, void *param3);
static void sub_0207ACA4(int param0, int param1, void *param2, void *param3);
void sub_0207ADB4(int param0, int param1, void *param2, void *param3);
static void sub_0207ACB4(SysTask *param0, void *param1);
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

void sub_0207ADB4(int param0, int param1, void *param2, void *param3)
{
    BattleSystem *battleSys = (BattleSystem *)param3;

    BattleSystem_SetLinkServerSenderState(battleSys, 255);
    BattleSystem_SetLinkClientReceiverState(battleSys, 255);
    BattleSystem_SetCommandIsEndWait(battleSys, 1);
}

void PalPad_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination)
{
    CharCode_Copy(destination->trainerName, TrainerInfo_Name(trainerInfo));

    destination->trainerId = TrainerInfo_ID(trainerInfo);
    destination->language = TrainerInfo_Language(trainerInfo);
    destination->gameCode = TrainerInfo_GameCode(trainerInfo);
    destination->gender = TrainerInfo_Gender(trainerInfo);

    for (int i = 0; i < PAL_PAD_ENTRIES; i++) {
        destination->associatedTrainerIds[i] = source[i].trainerId;
        destination->associatedTrainerGameCodes[i] = source[i].gameCode;
        destination->associatedTrainerLanguages[i] = source[i].language;
        destination->associatedTrainerGenders[i] = source[i].gender;
    }
}

void sub_0207AE34(int param0, int param1, void *param2, void *commState)
{
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;

    if (CommSys_CurNetId() != param0) {
        PalPad_PushEntries(linkBattleCommState->dto->palPad, (PalPad *)param2, 1, HEAP_ID_BATTLE);
    }

    linkBattleCommState->recvCount++;
}

int sub_0207AE64(void)
{
    return 136;
}
