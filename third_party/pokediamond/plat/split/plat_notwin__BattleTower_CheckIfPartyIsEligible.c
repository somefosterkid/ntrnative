/* BattleTower_CheckIfPartyIsEligible: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/BattleTower_CheckIfPartyIsEligible.h"
#include "constants/pokemon.h"
#include "generated/pokemon_data_params.h"
#include "inlines.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "struct_defs/pokemon.h"

#include "battle_tower.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "notwin/BattleTower_CheckIfPartyIsEligible.h"
BOOL CheckIfItemIsAlreadyUsed(BattleFrontierEligibleMon *param0, u16 species, u16 item, int count);
BOOL CheckForValidPartySubset(BattleFrontierEligibleMon *eligibleMons, int numNeeded, int numEligible, int firstCount);

BOOL BattleTower_CheckIfPartyIsEligible(u16 numMonsNeeded, SaveData *saveData, u8 checkItems)
{
    u8 i, numVerified, partySize;
    BattleFrontierEligibleMon verifiedMons[MAX_PARTY_SIZE];

    Party *party = SaveData_GetParty(saveData);
    partySize = Party_GetCurrentCount(party);

    if (partySize < numMonsNeeded) {
        return 0;
    }

    for (i = 0, numVerified = 0; i < partySize; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
        u16 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        u16 item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);

        if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) != FALSE) {
            continue;
        }

        if (Pokemon_IsOnBattleFrontierBanlist(species) == TRUE) {
            continue;
        }

        if (CheckIfItemIsAlreadyUsed(verifiedMons, species, item, numVerified) == TRUE) {
            continue;
        }

        verifiedMons[numVerified].species = species;
        verifiedMons[numVerified].item = item;
        numVerified++;
    }

    if (numVerified < numMonsNeeded) {
        return FALSE;
    }

    return CheckForValidPartySubset(verifiedMons, numMonsNeeded, numVerified, numVerified - numMonsNeeded + 1);
}
