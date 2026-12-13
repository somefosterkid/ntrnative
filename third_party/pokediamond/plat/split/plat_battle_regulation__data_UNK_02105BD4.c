#include "battle_regulation.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"

#include "message.h"
#include "savedata.h"
#include "string_gf.h"

#include "res/text/bank/unk_0353.h"

int BattleRegulation_Size(void);

int BattleRegulation_SaveSize(void);

void BattleRegulation_Copy(const BattleRegulation *src, BattleRegulation *dst);

void RegulationBattles_Init(BattleRegulationData *regulationData);

void BattleRegulation_GetName(const BattleRegulation *regulation, String *string);

String *BattleRegulation_GetNameString(const BattleRegulation *regulation, enum HeapID heapID);

int BattleRegulation_GetRuleValue(const BattleRegulation *regulation, enum BattleRegulationRule rule);

BattleRegulation *BattleRegulation_Load(SaveData *saveData, int index);

void BattleRegulation_Save(SaveData *saveData, const BattleRegulation *regulation);

BattleRegulation BattleRegulation_PredefinedRules[] = {
    {
        .name = { CHAR_EOS },
        .maxTotalLevel = 0,
        .teamSize = 3,
        .maxLevel = 50,
        .heightRestriction = 0,
        .weightRestriction = 0,
        .evolutionRestriction = 1,
        .specialSpeciesRestriction = 0,
        .speciesUniqueness = 0,
        .itemUniqueness = 0,
        .moveRestrictions = 0,
    },
    {
        .name = { CHAR_EOS },
        .maxTotalLevel = 80,
        .teamSize = 3,
        .maxLevel = 30,
        .heightRestriction = -20,
        .weightRestriction = -20,
        .evolutionRestriction = 0,
        .specialSpeciesRestriction = 0,
        .speciesUniqueness = 0,
        .itemUniqueness = 0,
        .moveRestrictions = 0,
    },
    {
        .name = { CHAR_EOS },
        .maxTotalLevel = 0,
        .teamSize = 3,
        .maxLevel = 5,
        .heightRestriction = 0,
        .weightRestriction = 0,
        .evolutionRestriction = 0,
        .specialSpeciesRestriction = 0,
        .speciesUniqueness = 0,
        .itemUniqueness = 0,
        .moveRestrictions = 1,
    },
    {
        .name = { CHAR_EOS },
        .maxTotalLevel = 0,
        .teamSize = 3,
        .maxLevel = 50,
        .heightRestriction = 0,
        .weightRestriction = -99,
        .evolutionRestriction = 0,
        .specialSpeciesRestriction = 0,
        .speciesUniqueness = 0,
        .itemUniqueness = 0,
        .moveRestrictions = 0,
    },
    {
        .name = { CHAR_EOS },
        .maxTotalLevel = 0,
        .teamSize = 4,
        .maxLevel = 50,
        .heightRestriction = 0,
        .weightRestriction = 0,
        .evolutionRestriction = 1,
        .specialSpeciesRestriction = 0,
        .speciesUniqueness = 0,
        .itemUniqueness = 0,
        .moveRestrictions = 0,
    },
};

extern BattleRegulation BattleRegulation_DefaultRule;

const BattleRegulation *BattleRegulation_GetByIndex(SaveData *saveData, int index);

void BattleRegulation_GetNameByIndex(SaveData *saveData, int index, String *string, enum HeapID heapID);

const BattleRegulation *BattleRegulation_GetDefault(void);

int BattleRegulation_GetIndex(const BattleRegulation *regulation);
