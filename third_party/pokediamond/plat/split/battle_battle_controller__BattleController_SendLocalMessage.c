#include "constants/battle/battle_controller.h"
#include <nitro.h>
#include <string.h>
#include "constants/pokemon.h"
#include "constants/species.h"
#include "generated/genders.h"
#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/move_animation.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "communication_system.h"
#include "flags.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "unk_0202F1D4.h"
#include "unk_0207A6DC.h"

BOOL BattleController_RecvLocalMessage(BattleSystem *battleSys, void *message);
void BattleController_SendLocalMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);
void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);
void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);

void BattleController_SendLocalMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size)
{
    int i;
    BattleMessageInfo info;
    u8 *src;
    u8 *dest;
    u16 *writeIndex;
    u16 *endIndex;

    dest = BattleSystem_GetClientMessage(battleSys);
    writeIndex = BattleSystem_GetClientWriteIndex(battleSys);
    endIndex = BattleSystem_GetClientEndIndex(battleSys);

    if (writeIndex[0] + sizeof(BattleMessageInfo) + size + 1 > 0x1000) {
        endIndex[0] = writeIndex[0];
        writeIndex[0] = 0;
    }

    info.recipient = recipient;
    info.battler = battler;
    info.size = size;

    src = (u8 *)&info;

    for (i = 0; i < sizeof(BattleMessageInfo); i++) {
        dest[writeIndex[0]] = src[i];
        writeIndex[0]++;
    }

    src = (u8 *)message;

    for (i = 0; i < size; i++) {
        dest[writeIndex[0]] = src[i];
        writeIndex[0]++;
    }
}

void BattleController_TryRecvLocalMessage(BattleSystem *battleSys);

void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

void BattleController_EmitEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleController_EmitSubmitResult(BattleSystem *battleSys);

void BattleController_EmitUpdatePartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitSetCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleController_EmitUpdateHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);
