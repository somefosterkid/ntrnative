#include "enc_effects.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "generated/trainer_classes.h"

#include "overlay005/encounter_effect.h"

#include "field_battle_data_transfer.h"
#include "party.h"
#include "pokemon.h"
#include "unk_02054884.h"

#include "res/sound/pl_sound_data.naix"

// This needs to be moved to a constants file somewhere
#define ZONE_ID_PAL_PARK 251

typedef struct {
    u16 cutInEffect;
    u16 sdatBGMusic;
} EncEffectsPair;

enum EncEffectsPairID {
    ENCEFF_LEADER_ROARK,
    ENCEFF_LEADER_GARDENIA,
    ENCEFF_LEADER_WAKE,
    ENCEFF_LEADER_MAYLENE,
    ENCEFF_LEADER_FANTINA,
    ENCEFF_LEADER_CANDICE,
    ENCEFF_LEADER_BYRON,
    ENCEFF_LEADER_VOLKNER,

    ENCEFF_ELITE_FOUR_AARON,
    ENCEFF_ELITE_FOUR_BERTHA,
    ENCEFF_ELITE_FOUR_FLINT,
    ENCEFF_ELITE_FOUR_LUCIAN,
    ENCEFF_CHAMPION_CYNTHIA,

    ENCEFF_RIVAL,

    ENCEFF_SHAYMIN,
    ENCEFF_DIALGA_PALKIA,
    ENCEFF_UXIE_AZELF,
    ENCEFF_MESPRIT,
    ENCEFF_ARCEUS,
    ENCEFF_MINOR_LEGENDARIES, // Regigigas, Heatran, Darkrai
    ENCEFF_CRESSELIA,
    ENCEFF_KANTO_BIRDS,
    ENCEFF_GIRATINA,
    ENCEFF_REGI_TRIO,

    ENCEFF_GALACTIC_GRUNT,
    ENCEFF_GALACTIC_CMDR,
    ENCEFF_GALACTIC_CYRUS,

    ENCEFF_FRONTIER,
    ENCEFF_LINK_BATTLE,
    ENCEFF_DOUBLE_BATTLE,
    ENCEFF_DOUBLE_WILD,
    ENCEFF_FRONTIER_BRAIN,
    ENCEFF_DOUBLE_LEADER,

    ENCEFF_NORMAL_TRAINER,
    ENCEFF_NORMAL_WILD,

    ENCEFF_MAX,
};

extern const EncEffectsPair sEncEffectsTable[35];

u32 EncEffects_GetEffectPair(const FieldBattleDTO *dto);
u32 EncEffects_CutInEffectForPair(u32 effectPairID, const FieldBattleDTO *dto);
u32 EncEffects_BGMForPair(u32 effectPairID, const FieldBattleDTO *dto);
u32 EncEffects_TrainerClassEffect(u32 trainerClass);
u32 EncEffects_WildPokemonEffect(Party *wildParty);

u32 EncEffects_GetEffectPair(const FieldBattleDTO *dto)
{
    u32 battleType = dto->battleType;

    if (battleType & BATTLE_TYPE_TRAINER) {
        u32 trainerEffect = EncEffects_TrainerClassEffect(dto->trainer[1].header.trainerType);

        if (battleType & BATTLE_TYPE_FRONTIER) {
            if (trainerEffect == 28) {
                return trainerEffect;
            }

            if (battleType & BATTLE_TYPE_DOUBLES) {
                return 26;
            }

            return 24;
        }

        if (trainerEffect == 21 || trainerEffect == 22 || trainerEffect == 23) {
            return trainerEffect;
        }

        if (battleType & BATTLE_TYPE_DOUBLES) {
            return 26;
        }

        if (battleType & BATTLE_TYPE_LINK) {
            return 25;
        }

        return trainerEffect;
    }

    u32 pokemonEffect = EncEffects_WildPokemonEffect(dto->parties[1]);

    if (pokemonEffect < 30) {
        return pokemonEffect;
    }

    if (battleType & BATTLE_TYPE_DOUBLES) {
        return 27;
    }

    return pokemonEffect;
}
