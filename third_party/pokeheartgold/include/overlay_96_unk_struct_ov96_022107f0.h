#ifndef POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_022107F0_H
#define POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_022107F0_H

#include "global.h"

#include "pokeathlon/pokeathlon.h"

// Ov96JumpCell: one 0x14-byte (DS) obstacle cell of the Jump event (ov96_02210980 / ov96_0221090C / ov96_02210AE0 / ov96_022109D8 / ov96_02210BD0).
// The course pointer is a real pointer (8 bytes on the PC): a raw DS offset into this struct is wrong there.
typedef struct Ov96JumpCell {
    PokeathlonCourseData *course; // 0x0
    s16 unk_4;                    // 0x4
    s16 unk_6;                    // 0x6
    s16 unk_8;                    // 0x8
    u32 flag : 1;                 // 0xc
    u32 idx : 2;
    u32 unkC_3 : 2;
    u32 unkC_5 : 2;
    u32 state : 4;
    u32 timer : 8;
    u32 unkC_19 : 13;
    u8 unk_10;                    // 0x10
} Ov96JumpCell;                   // DS 0x14

// Ov96JumpRow: three cells of one entry, DS 0x3c.
typedef struct Ov96JumpRow {
    Ov96JumpCell cells[3];
} Ov96JumpRow;

// Ov96JumpState: the heap block of ov96_022107F0 (UnkStruct_ov96_0220E3F0.unk_C8), DS 0xc0.
typedef struct Ov96JumpState {
    enum HeapID heapId;      // 0x0
    PokeathlonCourseData *course; // 0x4
    Ov96JumpRow rows[3];     // 0x8
    u8 count;                // 0xbc rows in use (4 - participants)
} Ov96JumpState;

#endif
