/* BtlCmd_TryWhirlwind: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle/battle_system.h"
#include "generated/pokemon_data_params.h"
#include "math_util.h"
#include "party.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"
#include "../notwin/battle_lib_dp.h"

s32 ov11_022302BC(void *, s32);

s32 ov11_0223A404(void *);

s32 BtlCmd_TryWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx) {
    s32 jumpOnFail;
    u32 battleType;

    ov11_0223A424(battleCtx, 1);
    jumpOnFail = ov11_0223A404(battleCtx);
    battleType = BattleSystem_GetBattleType(battleSys);

    if (battleType & 1) {
        Party *defenderParty;
        Pokemon *mon;
        s32 defenderPartyCount;
        s32 eligibleMons = 0, maxActiveMons, i, partyStart, partyEnd, max;
        s32 selectedSlot1, selectedSlot2;

        defenderParty = BattleSystem_GetParty(battleSys, battleCtx->defender);
        defenderPartyCount = BattleSystem_GetPartyCount(battleSys, battleCtx->defender);

        if ((battleType & 8) || ((battleType & 0x10) && BattleSystem_GetBattlerSide(battleSys, battleCtx->defender))) {
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 1;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[battleCtx->defender];
        } else if (battleType & 2) {
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 2;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[ov11_022302BC(battleSys, battleCtx->defender)];
        } else {
            partyStart = 0;
            partyEnd = defenderPartyCount;
            max = defenderPartyCount;
            maxActiveMons = 1;
            selectedSlot1 = battleCtx->selectedPartySlot[battleCtx->defender];
            selectedSlot2 = battleCtx->selectedPartySlot[battleCtx->defender];
        }

        for (i = partyStart; i < partyEnd; i++) {
            mon = Party_GetPokemonBySlotIndex(defenderParty, i);
            if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == 0
                && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                eligibleMons++;
            }
        }

        if (eligibleMons <= maxActiveMons) {
            ov11_0223A424(battleCtx, jumpOnFail);
        } else if (BattleSystem_CanWhirlwind_DP(battleCtx)) {
            do {
                do {
                    i = LCRNG_Next() % max;
                    i += partyStart;
                } while (i == selectedSlot1 || i == selectedSlot2);

                mon = Party_GetPokemonBySlotIndex(defenderParty, i);
            } while (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL) == 0
                || Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == 1
                || Pokemon_GetValue(mon, MON_DATA_HP, NULL) == 0);

            battleCtx->switchedPartySlot[battleCtx->defender] = i;
        } else {
            ov11_0223A424(battleCtx, jumpOnFail);
        }
    } else if (BattleSystem_CanWhirlwind_DP(battleCtx) == 0) {
        ov11_0223A424(battleCtx, jumpOnFail);
    }
    return 0;
}
