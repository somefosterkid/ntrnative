#ifndef POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_B9_A8_H
#define POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_B9_A8_H

#include "constants/heap.h"

struct ManagedSprite;
struct PokeathlonCourseData;
struct SpriteSystem;
struct SpriteManager;

typedef union Ov96HudSlot {
    u32 raw;
    struct {
        u32 a : 9;
        u32 b : 9;
        u32 val : 8;
        u32 c : 6;
    } f;
} Ov96HudSlot;

// Object built by ov96_0220B374 (alloc 0x48).
typedef struct UnkStruct_ov96_0220B9A8 {
    enum HeapID heapId;
    struct SpriteSystem *spriteSystem;
    struct SpriteManager *spriteManager;
    struct PokeathlonCourseData *course;
    struct ManagedSprite *sprites[9]; // 0x10
    Ov96HudSlot slots[3];              // 0x34
    u32 sel : 2;                      // 0x40
    u32 mode : 8;
    u32 cnt40 : 11;
    u32 timer : 11;
    u32 val : 8; // 0x44
    u32 flag : 1;
    u32 flag2 : 1;
    u32 state : 6;
    u32 phase : 8;
    u32 cnt : 8;
} UnkStruct_ov96_0220B9A8;

// sizeof(UnkStruct_ov96_0220B9A8) == 0x48

#endif // POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_B9_A8_H
