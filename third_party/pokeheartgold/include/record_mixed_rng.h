#ifndef POKEHEARTGOLD_RECORD_MIXED_RNG_H
#define POKEHEARTGOLD_RECORD_MIXED_RNG_H

#include "global.h"

enum RecordMixedRNGEntry {
    RECORD_MIXED_RNG_PLAYER_ORIGINAL,
    RECORD_MIXED_RNG_PLAYER_OVERRIDE,
    RECORD_MIXED_RNG_QUEUE_0,
    RECORD_MIXED_RNG_QUEUE_1,
    RECORD_MIXED_RNG_QUEUE_2,
    RECORD_MIXED_RNG_QUEUE_3,

    RECORD_MIXED_RNG_MAX,
};

enum RecordMixedRNGName {
    RECORD_MIXED_RNG_GROUP_NAME,
    RECORD_MIXED_RNG_PLAYER_NAME,
};

typedef struct RecordMixedRNG {
    u16 groupName[7 + 1];
    u16 playerName[7 + 1];
    u8 gender;
    u8 language;
    u16 dummy;
    u32 seed;
    u32 rand;
} RecordMixedRNG;

#endif //POKEHEARTGOLD_RECORD_MIXED_RNG_H
