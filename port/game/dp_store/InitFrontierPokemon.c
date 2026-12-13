/* InitFrontierPokemon: the form bits (Platinum only) are not written by the D/P code. No Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define FlagIndex MaskOfFlagNo
#define Pokemon_GetNatureOf GetNatureFromPersonality
#define Pokemon_IsPersonalityShiny CalcShininessByOtIdAndPersonality
#define SpeciesData_GetSpeciesValue GetMonBaseStat

#include "struct_defs/battle_tower.h"
#include "constants/heap.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "flags.h"
#include "generated/moves.h"
#include "generated/pokemon_stats.h"
#include "generated/species_data_params.h"
#include "global/pm_version.h"
#include "nitro/mi/memory.h"
#include "overlay104/frontier_opponents.h"
#include "pokemon.h"
#include "struct_defs/frontier_pokemon_base.h"

extern const u16 ov06_02250C68[4];
u16 ov06_022441F4(BattleTower *battleTower);
void GetSpeciesNameIntoArray(int species, enum HeapID heapID, u16 *dst);
void ov06_02244CF8(FrontierPokemonBase *monData, int narcIdx);

u32 InitFrontierPokemon(BattleTower *battleTower, FrontierPokemon *mon, u16 monSetID, u32 otID, u32 personality, u8 ivs, u8 index, BOOL giveReservedItem, enum HeapID heapID)
{
    int i;
    u32 newPersonality;
    FrontierPokemonBase monBase;

    MI_CpuClear8(mon, sizeof(FrontierPokemon));
    ov06_02244CF8(&monBase, monSetID);

    mon->species = monBase.species;

    if (giveReservedItem) {
        mon->item = ov06_02250C68[index];
    } else {
        mon->item = monBase.item;
    }

    u8 friendship = MAX_FRIENDSHIP_VALUE;

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        mon->moves[i] = monBase.moves[i];

        if (monBase.moves[i] == MOVE_FRUSTRATION) {
            friendship = 0;
        }
    }

    mon->otID = otID;

    if (personality == 0) {
        do {
            // two calls in this order: the low half first
            newPersonality = ov06_022441F4(battleTower);
            newPersonality |= ov06_022441F4(battleTower) << 16;
            // D/P's own condition (Platinum's is ||): a wrong nature is only drawn again when the result is shiny
        } while (monBase.nature != Pokemon_GetNatureOf(newPersonality) && Pokemon_IsPersonalityShiny(otID, newPersonality) == TRUE);

        mon->personality = newPersonality;
    } else {
        mon->personality = personality;
        newPersonality = personality;
    }

    mon->hpIV = ivs;
    mon->atkIV = ivs;
    mon->defIV = ivs;
    mon->speedIV = ivs;
    mon->spAtkIV = ivs;
    mon->spDefIV = ivs;

    int evs = 0;

    for (i = 0; i < STAT_MAX; i++) {
        if (monBase.evFlags & FlagIndex(i)) {
            evs++;
        }
    }

    if (MAX_EVS_ALL_STATS / evs > MAX_EVS_SINGLE_STAT) {
        evs = MAX_EVS_SINGLE_STAT;
    } else {
        evs = MAX_EVS_ALL_STATS / evs;
    }

    for (i = 0; i < 6; i++) {
        if (monBase.evFlags & FlagIndex(i)) {
            mon->evList[i] = evs;
        }
    }

    mon->combinedPPUps = 0;
    mon->language = gGameLanguage;

    i = SpeciesData_GetSpeciesValue(mon->species, SPECIES_DATA_ABILITY_2);

    if (i) {
        if (mon->personality & 1) {
            mon->ability = i;
        } else {
            mon->ability = SpeciesData_GetSpeciesValue(mon->species, SPECIES_DATA_ABILITY_1);
        }
    } else {
        mon->ability = SpeciesData_GetSpeciesValue(mon->species, SPECIES_DATA_ABILITY_1);
    }

    mon->friendship = friendship;
    GetSpeciesNameIntoArray(mon->species, heapID, &mon->nickname[0]);

    return newPersonality;
}
