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

void BattleController_EmitUpdatePartyMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitSetCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleController_EmitUpdateHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    HPGaugeUpdateMessage message;
    Pokemon *pokemon = BattleSystem_GetPartyPokemon(battleSys, battler, battleCtx->selectedPartySlot[battler]);
    int species = Pokemon_GetValue(pokemon, MON_DATA_SPECIES, NULL);
    int level = Pokemon_GetValue(pokemon, MON_DATA_LEVEL, NULL);

    message.command = BATTLE_COMMAND_UPDATE_HP_GAUGE;
    message.level = battleCtx->battleMons[battler].level;
    message.curHP = battleCtx->battleMons[battler].curHP;
    message.maxHP = battleCtx->battleMons[battler].maxHP;
    message.hpCalcTemp = battleCtx->hpCalcTemp;

    if ((battleCtx->battleMons[battler].species == SPECIES_NIDORAN_F || battleCtx->battleMons[battler].species == SPECIES_NIDORAN_M)
        && battleCtx->battleMons[battler].hasNickname == FALSE) {
        message.gender = GENDER_NONE;
    } else {
        message.gender = battleCtx->battleMons[battler].gender;
    }

    message.exp = battleCtx->battleMons[battler].exp - Pokemon_GetSpeciesBaseExpAt(species, level);
    message.expToNextLevel = Pokemon_GetSpeciesBaseExpAt(species, level + 1) - Pokemon_GetSpeciesBaseExpAt(species, level);

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(HPGaugeUpdateMessage));
}

void BattleController_EmitRestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);
