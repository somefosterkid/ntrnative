#ifndef POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_BE28_H
#define POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_BE28_H

#include "constants/heap.h"

struct ManagedSprite;
struct PokeathlonCourseData;
struct SpriteSystem;
struct SpriteManager;
struct SysTask;
struct Ov96SpriteSet;
struct Ov96SpriteSetElem;

// One rival panel of the Power event HUD (ov96_0220BE28 builds it; 0x3c bytes on DS).
typedef struct UnkStruct_ov96_0220BE28 {
    struct PokeathlonCourseData *course;    // 0x00
    struct Ov96SpriteSetElem *elems[3];     // 0x04 the rival's three mons (ov96_021EAA04)
    u32 w10[3];                             // 0x10 per-mon gauge scale (stat table)
    struct ManagedSprite *sprites[6];       // 0x1C digit, marker, gauge, bar, swap A, swap B
    struct SysTask *task;                   // 0x34 ov96_0220C15C swap task, NULL when idle
    u32 target : 2;                         // 0x38 mon the swap task moves to
    u32 state : 4;                          // swap task state
    u32 cnt : 8;                            // swap task frame counter
    u32 busy : 1;                           // swap task running
    u32 shown : 8;                          // value the digit sprite shows
    u32 cur : 2;                            // mon on screen
    u32 a : 2;                              // participant index
    u32 b : 2;                              // panel slot (participant index minus the player)
    u32 pad38 : 3;
} UnkStruct_ov96_0220BE28;

// sizeof(UnkStruct_ov96_0220BE28) == 0x3c

// Object built by ov96_0220B7F4 (alloc 0xC8 on DS): the three rival panels.
typedef struct UnkStruct_ov96_0220B7F4 {
    enum HeapID heapId;                     // 0x00
    struct SpriteSystem *spriteSystem;      // 0x04
    struct SpriteManager *spriteManager;    // 0x08
    struct PokeathlonCourseData *course;    // 0x0C
    struct Ov96SpriteSet *spriteSet;        // 0x10
    UnkStruct_ov96_0220BE28 panels[3];      // 0x14
} UnkStruct_ov96_0220B7F4;

// sizeof(UnkStruct_ov96_0220B7F4) == 0xc8

// One participant's Power race state (4 bytes each, data copy area + 0xF0, read by ov96_0220C40C).
typedef struct Ov96PowerRaceEntry {
    u32 shown : 8;  // value for the digit sprite
    u32 count : 8;  // gauge numerator
    u32 power : 8;  // >= 50 shows the bar sprite
    u32 val : 2;    // mon in play
    u32 hit : 1;
    u32 unk_27 : 5;
} Ov96PowerRaceEntry;

#endif // POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_0220_BE28_H
