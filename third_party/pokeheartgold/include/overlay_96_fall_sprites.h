#ifndef POKEHEARTGOLD_OVERLAY_96_FALL_SPRITES_H
#define POKEHEARTGOLD_OVERLAY_96_FALL_SPRITES_H

#include "constants/heap.h"

#include "sprite_system.h"

// hk773: one falling/swaying sprite of Ov96FallSprites (0x18 bytes on DS), moved by ov96_021ECF48.
typedef struct Ov96FallEntry {
    ManagedSprite *sprite; // 0x00
    fx32 amplitude;        // 0x04
    fx32 velY;             // 0x08
    fx32 x;                // 0x0C
    fx32 y;                // 0x10
    u32 angle : 16;        // 0x14
    u32 speed : 4;
    u32 active : 1;
    u32 passed : 1;
    u32 unk_14_22 : 10;
} Ov96FallEntry;

// hk773: the 0x180-byte object of ov96_021ED054 (stored in Ov96App_021ED1D0.unk_90).
typedef struct Ov96FallSprites {
    enum HeapID heapId;          // 0x000
    Ov96FallEntry entries[15];   // 0x004
    SpriteSystem *spriteSystem;  // 0x16C
    SpriteManager *spriteManager; // 0x170
    u32 timer;                   // 0x174
    u32 interval;                // 0x178 ov96_021ED6E8
    u32 enabled;                 // 0x17C set by ov96_021ED158
} Ov96FallSprites;

#endif
