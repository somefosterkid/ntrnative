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

void BattleController_EmitSetCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot)
{
    CommandSetMessage message;
    int i;
    int battlerType;
    int monSpeciesOrEgg;
    int cnt;
    Party *party;
    Pokemon *pokemon;
    u32 battleType;
    int battlersCanPickCommandMask;

    MI_CpuClearFast(&message, sizeof(CommandSetMessage));
    BattleIO_ClearBuffer(BattleSystem_GetBattleContext(battleSys), battler);

    battlersCanPickCommandMask = 0;

    for (i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (Battler_CanPickCommand(battleCtx, i) == 0) {
            battlersCanPickCommandMask |= FlagIndex(i);
        }
    }

    message.command = BATTLE_COMMAND_SET_COMMAND_SELECTION;
    message.partySlot = partySlot;
    message.switchingOrCanPickCommandMask = battleCtx->battlersSwitchingMask | battlersCanPickCommandMask;

    battleType = BattleSystem_GetBattleType(battleSys);

    if ((battleType & BATTLE_TYPE_DOUBLES) && ((battleType & BATTLE_TYPE_2vs2) == FALSE)) {
        battlerType = battler & BATTLER_THEM;
    } else {
        battlerType = battler;
    }

    party = BattleSystem_GetParty(battleSys, battlerType);
    cnt = 0;

    for (i = 0; i < Party_GetCurrentCount(party); i++) {
        pokemon = Party_GetPokemonBySlotIndex(party, battleCtx->partyOrder[battlerType][i]);
        monSpeciesOrEgg = Pokemon_GetValue(pokemon, MON_DATA_SPECIES_OR_EGG, NULL);

        if (monSpeciesOrEgg && monSpeciesOrEgg != SPECIES_EGG) {
            if (Pokemon_GetValue(pokemon, MON_DATA_HP, NULL)) {
                if (Pokemon_GetValue(pokemon, MON_DATA_STATUS, NULL)) {
                    message.ballStatus[PARTY_GAUGE_OURS][cnt] = STOCK_STATUS_HAS_STATUS_CONDITION;
                } else {
                    message.ballStatus[PARTY_GAUGE_OURS][cnt] = STOCK_STATUS_MON_ALIVE;
                }
            } else {
                message.ballStatus[PARTY_GAUGE_OURS][cnt] = STOCK_STATUS_MON_FAINTED;
            }

            if (battleType & (BATTLE_TYPE_LINK | BATTLE_TYPE_SAFARI | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_PAL_PARK)) {
                message.expPercents[cnt] = 0;
            } else {
                message.expPercents[cnt] = Pokemon_GetPercentToNextLevel(pokemon);
            }

            cnt++;
        }
    }

    if (((battleType & (BATTLE_TYPE_LINK | BATTLE_TYPE_2vs2)) == (BATTLE_TYPE_LINK | BATTLE_TYPE_2vs2))
        || (battleType & BATTLE_TYPE_TAG)
        || (battleType == (BATTLE_TYPE_TRAINER_DOUBLES | BATTLE_TYPE_2vs2 | BATTLE_TYPE_AI))
        || (battleType == ((BATTLE_TYPE_TRAINER_DOUBLES | BATTLE_TYPE_2vs2 | BATTLE_TYPE_AI) | BATTLE_TYPE_FRONTIER))) {
        if (BattleSystem_GetBattlerSide(battleSys, battler)) {
            battlerType = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_PLAYER_SIDE_SLOT_1);
        } else {
            battlerType = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_ENEMY_SIDE_SLOT_1);
        }

        party = BattleSystem_GetParty(battleSys, battlerType);
        cnt = 0;

        for (i = 0; i < Party_GetCurrentCount(party); i++) {
            pokemon = Party_GetPokemonBySlotIndex(party, battleCtx->partyOrder[battlerType][i]);
            monSpeciesOrEgg = Pokemon_GetValue(pokemon, MON_DATA_SPECIES_OR_EGG, NULL);

            if (monSpeciesOrEgg && monSpeciesOrEgg != SPECIES_EGG) {
                if (Pokemon_GetValue(pokemon, MON_DATA_HP, NULL)) {
                    if (Pokemon_GetValue(pokemon, MON_DATA_STATUS, NULL)) {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_HAS_STATUS_CONDITION;
                    } else {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_ALIVE;
                    }
                } else {
                    message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_FAINTED;
                }

                cnt++;
            }
        }

        if (BattleSystem_GetBattlerSide(battleSys, battler)) {
            battlerType = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_PLAYER_SIDE_SLOT_2);
        } else {
            battlerType = BattleSystem_GetBattlerOfType(battleSys, BATTLER_TYPE_ENEMY_SIDE_SLOT_2);
        }

        party = BattleSystem_GetParty(battleSys, battlerType);
        cnt = 3;

        for (i = 0; i < Party_GetCurrentCount(party); i++) {
            pokemon = Party_GetPokemonBySlotIndex(party, battleCtx->partyOrder[battlerType][i]);
            monSpeciesOrEgg = Pokemon_GetValue(pokemon, MON_DATA_SPECIES_OR_EGG, NULL);

            if (monSpeciesOrEgg && monSpeciesOrEgg != SPECIES_EGG) {
                if (Pokemon_GetValue(pokemon, MON_DATA_HP, NULL)) {
                    if (Pokemon_GetValue(pokemon, MON_DATA_STATUS, NULL)) {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_HAS_STATUS_CONDITION;
                    } else {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_ALIVE;
                    }
                } else {
                    message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_FAINTED;
                }

                cnt++;
            }
        }
    } else {
        battlerType = BattleSystem_GetEnemyInSlot(battleSys, battler, ENEMY_IN_SLOT_LEFT);
        party = BattleSystem_GetParty(battleSys, battlerType);
        cnt = 0;

        for (i = 0; i < Party_GetCurrentCount(party); i++) {
            pokemon = Party_GetPokemonBySlotIndex(party, battleCtx->partyOrder[battlerType][i]);
            monSpeciesOrEgg = Pokemon_GetValue(pokemon, MON_DATA_SPECIES_OR_EGG, NULL);

            if (monSpeciesOrEgg && monSpeciesOrEgg != SPECIES_EGG) {
                if (Pokemon_GetValue(pokemon, MON_DATA_HP, NULL)) {
                    if (Pokemon_GetValue(pokemon, MON_DATA_STATUS, NULL)) {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_HAS_STATUS_CONDITION;
                    } else {
                        message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_ALIVE;
                    }
                } else {
                    message.ballStatus[PARTY_GAUGE_THEIRS][cnt] = STOCK_STATUS_MON_FAINTED;
                }

                cnt++;
            }
        }
    }

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        message.moves[i] = BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_1 + i, NULL);
        message.curPP[i] = BattleMon_Get(battleCtx, battler, BATTLEMON_CUR_PP_1 + i, NULL);
        message.maxPP[i] = BattleMon_Get(battleCtx, battler, BATTLEMON_MAX_PP_1 + i, NULL);
    }

    message.curHP = battleCtx->battleMons[battler].curHP;
    message.maxHP = battleCtx->battleMons[battler].maxHP;

    if (message.curHP) {
        if (battleCtx->battleMons[battler].status) {
            message.ballStatusBattler = STOCK_STATUS_HAS_STATUS_CONDITION;
        } else {
            message.ballStatusBattler = STOCK_STATUS_MON_ALIVE;
        }
    } else {
        message.ballStatusBattler = STOCK_STATUS_MON_FAINTED;
    }

    SendMessage(battleSys, COMM_RECIPIENT_CLIENT, battler, &message, sizeof(CommandSetMessage));
}

void BattleController_EmitUpdateHPGauge(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRestoreSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleController_EmitRefreshSprite(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler);
