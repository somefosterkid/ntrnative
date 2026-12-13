#include "battle_regulation_validation.h"

#include <nitro.h>

#include "constants/pokemon.h"

#include "battle_regulation.h"
#include "party.h"
#include "pokedex_heightweight.h"
#include "pokemon.h"

BOOL BattleRegulation_ValidatePokemon(const BattleRegulation *regulation, Pokemon *mon, const HeightWeightData *heightWeightData)
{
    u16 species = (u16)Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    int ruleValue, height, weight;

    if (regulation == NULL) {
        return TRUE;
    }

    ruleValue = BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_MAX_LEVEL);

    if (Pokemon_GetValue(mon, 0xa0, NULL) > ruleValue) {
        return FALSE;
    }

    if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL)) {
        return FALSE;
    }

    ruleValue = BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_EVOLUTION_RESTRICT);

    if (ruleValue == 0) {
        if (species != Pokemon_GetBaseSpeciesForBattle(species)) {
            return FALSE;
        }
    }

    ruleValue = BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_HEIGHT_RESTRICT);

    if (ruleValue != 0) {
        height = Pokedex_HeightWeightData_Height(heightWeightData, species);

        if (ruleValue > 0) {
            if (height < ruleValue) {
                return FALSE;
            }
        } else {
            if (height > (-ruleValue)) {
                return FALSE;
            }
        }
    }

    ruleValue = BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_WEIGHT_RESTRICT) * 10;

    if (ruleValue != 0) {
        weight = Pokedex_HeightWeightData_Weight(heightWeightData, species);

        if (ruleValue > 0) {
            if (weight < ruleValue) {
                return FALSE;
            }
        } else {
            if (weight > (-ruleValue)) {
                return FALSE;
            }
        }
    }

    ruleValue = BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_SPECIAL_SPECIES_RESTRICT);

    if (ruleValue == 0) {
        if (Pokemon_IsBannedFromBattleFrontier(mon)) {
            return FALSE;
        }
    }

    return TRUE;
}

enum BattleRegulationValidationResult BattleRegulation_ValidatePartySelection(const BattleRegulation *regulation, Party *party, const HeightWeightData *heightWeightData, u8 *selectedSlots);

BOOL BattleRegulation_FindValidTeamCombination(u16 *species, u16 *levels, u16 *used, int maxLevelSum, int slotIndex, int remainingSlots, int totalSlots);

enum BattleRegulationValidationResult BattleRegulation_SelectValidPokemon(const BattleRegulation *regulation, Party *party, const HeightWeightData *heightWeightData);
