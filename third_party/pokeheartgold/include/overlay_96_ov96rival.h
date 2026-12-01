#ifndef POKEHEARTGOLD_OVERLAY_96_OV96RIVAL_H
#define POKEHEARTGOLD_OVERLAY_96_OV96RIVAL_H

#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"

// One stat word of a rival: bits 0-8 / 9-17 value + max, 18-25 current value, 26-31 unused.
typedef struct Ov96RivalStat {
    u32 unk_0 : 9;
    u32 max : 9;
    u32 cur : 8;
    u32 unk_26 : 6;
} Ov96RivalStat;

// One computer-controlled rival of a Pokeathlon course (0x24 bytes on the DS). The raw word views (stat,
// unk_14, unk_18, unk_1C) and the bit-field views share the same storage.
typedef struct Ov96Rival {
    PokeathlonCourseData *course; // 0x00
    union {
        u32 stat[4];                // 0x04: bits 0-8 value, 18-25 key; [3] holds the stamina (starts at 100)
        Ov96RivalStat statBits[4];
    };
    union {
        u32 unk_14;                 // 0x14: bits 30-31 select stat[]
        struct {
            u32 unk_14_0 : 8;
            u32 cnt : 8;
            u32 key : 8;
            u32 mode : 6;
            u32 idx : 2;
        };
    };
    union {
        u32 unk_18;                 // 0x18
        struct {
            u32 unk_18_0 : 11;
            u32 timer : 11;
            u32 lim : 8;
            u32 bhi : 2;
        };
    };
    union {
        u32 unk_1C;                 // 0x1C
        struct {
            u32 n : 8;
            u32 flag : 1;
            u32 bit9 : 1;
            u32 unk_1C_10 : 22;
        };
    };
    u32 unk_20;                   // 0x20
} Ov96Rival;

// The rivals of one course (0x78 bytes, allocated by ov96_0220C93C).
typedef struct Ov96RivalSet {
    enum HeapID heapID;           // 0x00
    PokeathlonCourseData *course; // 0x04
    Ov96Rival rivals[3];          // 0x08
    u32 count;                    // 0x74
} Ov96RivalSet;

#endif // POKEHEARTGOLD_OVERLAY_96_OV96RIVAL_H
