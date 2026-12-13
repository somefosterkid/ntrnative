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

void BattleController_SendLocalMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

void BattleController_TryRecvLocalMessage(BattleSystem *battleSys);

void SendMessage(BattleSystem *battleSys, int recipient, int battler, void *message, u8 size);

void BattleController_EmitEscapeMessage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleController_EmitSubmitResult(BattleSystem *battleSys);

void BattleController_EmitUpdatePartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    UpdatePartyMonMessage message;
    int i;

    message.command = BATTLE_COMMAND_UPDATE_PARTY_MON;
    message.partySlot = battleCtx->selectedPartySlot[battler];
    message.mimickedMoveSlot = battleCtx->battleMons[battler].moveEffectsData.mimickedMoveSlot;
    message.curHP = battleCtx->battleMons[battler].curHP;
    message.heldItem = battleCtx->battleMons[battler].heldItem;
    message.knockedOffItemsMask = battleCtx->sideConditions[BattleSystem_GetBattlerSide(battleSys, battler)].knockedOffItemsMask;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        message.moves[i] = battleCtx->battleMons[battler].moves[i];
        message.ppCur[i] = battleCtx->battleMons[battler].ppCur[i];
    }

    if (message.curHP) {
        message.status = (battleCtx->battleMons[battler].status & ~MON_CONDITION_TOXIC_COUNTER);
        message.statusVolatile = battleCtx->battleMons[battler].statusVolatile;
    } else {
        message.status = 0;
        message.statusVolatile = battleCtx->battleMons[battler].statusVolatile;
    }

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(UpdatePartyMonMessage));
}

void BattleController_EmitSetCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleController_EmitUpdateHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);
