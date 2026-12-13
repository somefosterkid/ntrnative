#ifndef LAYER_POKEMON_DATA_BLOCK_B_H
#define LAYER_POKEMON_DATA_BLOCK_B_H

#include <nitro/types.h>

typedef struct PokemonDataBlockB {
    u16 moves[4];
    union { u8 moveCurrentPPs[4]; u8 movePP[4]; };
    union { u8 movePPUps[4]; u8 movePpUps[4]; };
    union {
        struct { u32 hpIV:5; u32 atkIV:5; u32 defIV:5; u32 spdIV:5; u32 spatkIV:5; u32 spdefIV:5; u32 isEgg:1; u32 isNicknamed:1; };   // D/P
        struct { u32 :5; u32 :5; u32 :5; u32 speedIV:5; u32 spAtkIV:5; u32 spDefIV:5; u32 :1; u32 hasNickname:1; };   // Platinum
    };
    union { u32 ribbonsGBA; u32 ribbonFlags; };
    union {
        struct { u8 fatefulEncounter:1; u8 gender:2; u8 alternateForm:5; };   // D/P
        struct { u8 :1; u8 :2; u8 form:5; };   // Platinum
    };
    union { u8 unused1; u8 HGSS_shinyLeaves; };
    union { u16 unused2; u16 Unused; };
    union { u16 EggLocation_PtHGSS; u16 Platinum_EggLocation; };
    union { u16 MetLocation_PtHGSS; u16 Platinum_MetLocation; };
} PokemonDataBlockB;

#endif // LAYER_POKEMON_DATA_BLOCK_B_H
