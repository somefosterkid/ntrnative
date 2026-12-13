/* PartyGaugeData_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_system.h"
#include "struct_defs/battle_system.h"
#include "battle/message_defs.h"
#include "battle/party_gauge.h"
#include "constants/battle.h"
#include "generated/species.h"
#include "nitro/mi/memory.h"
#include "party.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"

int ov11_022302BC(BattleSystem *battleSys, int battler);
int Party_GetCount(Party *party);
Pokemon *Party_GetMonByIndex(Party *party, int idx);
u32 GetMonData(Pokemon *mon, int param, void *dest);
static inline void PartyGaugeData_Fill(BattleContext *battleCtx, PartyGaugeData *partyGauge, Party *party, int battler, int slot);

void PartyGaugeData_New(BattleSystem *battleSys, BattleContext *battleCtx, PartyGaugeData *partyGauge, int command, int battler)
{
    MI_CpuClearFast(partyGauge, sizeof(PartyGaugeData));
    u32 battleType = BattleSystem_GetBattleType(battleSys);
    partyGauge->command = command;

    Party *party;
    int battler1;

    if ((battleType & (BATTLE_TYPE_LINK | BATTLE_TYPE_2vs2)) == (BATTLE_TYPE_LINK | BATTLE_TYPE_2vs2)
        || ((battleType & BATTLE_TYPE_TAG) && BattleSystem_GetBattlerSide(battleSys, battler))
        || ((battleType == BATTLE_TYPE_TRAINER_WITH_AI_PARTNER) && BattleSystem_GetBattlerSide(battleSys, battler))
        || battleType == BATTLE_TYPE_FRONTIER_WITH_AI_PARTNER) {
        if (BattleSystem_GetBattlerType(battleSys, battler) == BATTLER_PLAYER_2
            || BattleSystem_GetBattlerType(battleSys, battler) == BATTLER_ENEMY_2) {
            battler1 = battler;
            battler = ov11_022302BC(battleSys, battler);
        } else {
            battler1 = ov11_022302BC(battleSys, battler);
        }

        party = BattleSystem_GetParty(battleSys, battler1);
        PartyGaugeData_Fill(battleCtx, partyGauge, party, battler1, 0);

        party = BattleSystem_GetParty(battleSys, battler);
        PartyGaugeData_Fill(battleCtx, partyGauge, party, battler, 3);
    } else {
        if ((battleType & BATTLE_TYPE_DOUBLES) && (battleType & BATTLE_TYPE_2vs2) == FALSE) {
            battler = battler & 1;
        }

        party = BattleSystem_GetParty(battleSys, battler);
        PartyGaugeData_Fill(battleCtx, partyGauge, party, battler, 0);
    }
}

static inline void PartyGaugeData_Fill(BattleContext *battleCtx, PartyGaugeData *partyGauge, Party *party, int battler, int slot)
{
    for (int i = 0; i < Party_GetCount(party); i++) {
        Pokemon *mon = Party_GetMonByIndex(party, battleCtx->partyOrder[battler][i]);
        int species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG, NULL);

        if (species && species != SPECIES_EGG) {
            if (GetMonData(mon, MON_DATA_HP, NULL)) {
                if (GetMonData(mon, MON_DATA_STATUS, NULL)) {
                    partyGauge->status[slot] = STOCK_STATUS_HAS_STATUS_CONDITION;
                } else {
                    partyGauge->status[slot] = STOCK_STATUS_MON_ALIVE;
                }
            } else {
                partyGauge->status[slot] = STOCK_STATUS_MON_FAINTED;
            }

            slot++;
        }
    }
}
