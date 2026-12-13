#ifndef LAYER_POKEDEX_H
#define LAYER_POKEDEX_H

#include <nitro/types.h>

struct Pokedex {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u8 caughtFlags[60];
    /* 0x40 */ u32 caughtFlagsHi_Deoxys1;
    /* 0x44 */ u8 seenFlags[60];
    /* 0x80 */ u32 seenFlagsHi_Deoxys2;
    /* 0x84 */ u8 field_0084[64];
    /* 0xC4 */ u8 field_00C4[64];
    /* 0x104 */ u32 spindaPersonality;
    /* 0x108 */ u8 shellosGastrodon[2];
    /* 0x10A */ u8 burmyWormadam[2];
    /* 0x10C */ u8 seenUnown[28];
    /* 0x128 */ u8 unlockedGenderEntries;
    /* 0x129 */ u8 meister[14];
    /* 0x137 */ u8 unlockedForeignEntries;
    /* 0x138 */ u8 unlockedSinnohDex;
    /* 0x139 */ u8 unlockedNationalDex;
    /* 0x13A */ u8 padding_013A[2];
};

#endif // LAYER_POKEDEX_H
