#ifndef POKEHEARTGOLD_OVERLAY_96_TEXT_LIST_H
#define POKEHEARTGOLD_OVERLAY_96_TEXT_LIST_H

#include "pm_string.h"

// hk773: the Pokeathlon result text list (ov96_021E92E0: Heap_Alloc(heapId, 0x214) on DS), handed out as
// course->graphicsSystem. Entries are filled by ov96_021E95F8 / ov96_021E966C via ov96_021E9344.
typedef struct Ov96TextEntry {
    s32 unk_00;    // 0x00
    s32 unk_04;    // 0x04
    u8 unk_08;     // 0x08
    u8 rank;       // 0x09 standing (ties share a rank; ov96_021E93B4) / base-score index (ov96_0221A730)
    u16 score;     // 0x0A result of ov96_0221A57C / ov96_0221A730, summed per team by ov96_021E94EC
    s32 value;     // 0x0C
    String *text;  // 0x10 (String_New(0x25))
    String *text2; // 0x14 (String_New(0xB))
} Ov96TextEntry;

typedef struct Ov96TextList {
    s32 capacity;                  // 0x00
    s32 unk_04;                    // 0x04
    s32 count;                     // 0x08
    s32 unk_0C[6];                 // 0x0C
    Ov96TextEntry entries[12];     // 0x24
#if defined(SDK_PORT) || defined(NONMATCHING)
    Ov96TextEntry *sorted[12];     // 0x144 on the DS (4-byte slots): ov96_021E93B4's standings order, read by ov96_021E94EC / ov96_021E9570
#else
    s32 unk_144[12];               // 0x144 (the sprite res man arrays live in a different object)
#endif
    s32 rows[10][4];               // 0x174
} Ov96TextList;

#endif
