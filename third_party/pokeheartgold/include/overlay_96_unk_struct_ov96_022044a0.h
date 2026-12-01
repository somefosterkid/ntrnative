#ifndef POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_022044A0_H
#define POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_022044A0_H

// UnkStruct_ov96_022044A0: merged by tools/hg/promote.py from 1 m2c local copies (1 variants, base
// src/overlay_96_022044A0_022044A0.c) and 19 accesses; fields at every accessed offset, pads elsewhere.


#include "overlay_96_ov96_02203468work.h"

typedef struct UnkStruct_ov96_022044A0_c {
    Ov96_02203468Work_Item *a;
    u16 idx;
    u16 val;
} UnkStruct_ov96_022044A0_c;

typedef struct UnkStruct_ov96_022044A0 {
    Ov96_02203468Work_Item *a[12];
    Ov96_02203468Work_Ball *b[12];
    UnkStruct_ov96_022044A0_c c[12];
    u32 unk_C0;
    u8 unk_C4;
    u8 unk_C5;
    u8 unk_C6;
    u8 unk_C7;
    u8 unk_C8;
    u8 unk_C9;
    u8 unk_CA;
    u8 pad_CB[0x1];
} UnkStruct_ov96_022044A0;

// sizeof(UnkStruct_ov96_022044A0) == 0xcc

#endif // POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_022044A0_H
