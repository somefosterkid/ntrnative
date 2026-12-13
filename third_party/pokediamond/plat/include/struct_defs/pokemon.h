#ifndef POKEPLATINUM_STRUCT_POKEMON_H
#define POKEPLATINUM_STRUCT_POKEMON_H

#include "constants/moves.h"
#include "constants/string.h"

#include "struct_defs/seal_case.h"

#include "charcode.h"
#include "mail.h"

// clang-format off
/**
 * @brief Block A of the BoxPokemon data structure
 */
#include "../../../layer/pokemon_data_block_a.h"

/**
 * @brief Block B of the BoxPokemon data structure
 */
#include "../../../layer/pokemon_data_block_b.h"

/**
 * @brief Block C of the BoxPokemon data structure
 */
#include "../../../layer/pokemon_data_block_c.h"

/**
 * @brief Block D of the BoxPokemon data structure
 */
typedef struct PokemonDataBlockD {
    /* 0x00 */ u16 otName[TRAINER_NAME_LEN + 1];

    /* 0x10 */ u8 eggYear;
    /* 0x11 */ u8 eggMonth;
    /* 0x12 */ u8 eggDay;

    /* 0x13 */ u8 metYear;
    /* 0x14 */ u8 metMonth;
    /* 0x15 */ u8 metDay;

    /* 0x16 */ u16 EggLocation_DP;
    /* 0x18 */ u16 MetLocation_DP;

    /* 0x1A */ u8 pokerus;
    /* 0x1B */ u8 pokeball;
    /* 0x1C */ u8 metLevel : 7;
               u8 otGender : 1;
    /* 0x1D */ u8 metTerrain;
    /* 0x1E */ u16 unused; //!< Stores Apricorn Ball and Mood from HGSS. Unused otherwise.
} PokemonDataBlockD;

typedef union {
    PokemonDataBlockA blockA;
    PokemonDataBlockB blockB;
    PokemonDataBlockC blockC;
    PokemonDataBlockD blockD;
} PokemonDataBlock;

/**
 * @brief Boxed Pokemon data structure
 */
#include "../../../layer/box_pokemon.h"
// clang-format on

/**
 * @brief Party Pokemon data structure
 *  This is used to store stats for a pokemon while it is in the players party.
 *  Rather than recalculating stats after each battle, they're stored here.
 */
typedef struct PartyPokemon {
    /* 0x088 */ u32 status; //!< The Pokemon's current status condition.
    /* 0x08C */ u8 level; //!< The Pokemon's current level, as computed from its total EXP value and its species' level curve.
    /* 0x08D */ u8 ballCapsuleID; //!< The ID of the ball capsule attached to the Pokemon.
    /* 0x08E */ u16 hp; //!< The Pokemon's current HP.
    /**/ u16 maxHP;
    /**/ u16 attack;
    /* 0x094 */ u16 defense; //!< The Pokemon's Defense stat.
    /**/ u16 speed;
    /**/ u16 spAtk;
    /* 0x09A */ u16 spDef; //!< The Pokemon's Special Defense stat.
    /* 0x09C */ Mail mail;
    /* 0x0D4 */ BallCapsule ballCapsule;
} PartyPokemon;

/**
 * @brief The main Pokemon data structure
 */
#include "../../../layer/pokemon.h"

#endif // POKEPLATINUM_STRUCT_POKEMON_H
