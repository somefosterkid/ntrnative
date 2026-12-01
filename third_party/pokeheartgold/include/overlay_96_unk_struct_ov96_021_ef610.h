#ifndef POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_021_EF610_H
#define POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_021_EF610_H

// UnkStruct_ov96_021EF610: merged by tools/hg/promote.py from 1 m2c local copies (1 variants, base
// src/overlay_96_021EF610_021EF610.c) and 104 accesses; fields at every accessed offset, pads elsewhere.

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_96_sub_bg.h"
#include "filesystem.h"
#include "sprite_system.h"

struct Ov98TextSys;
struct PokeathlonCourseData;

typedef struct UnkStruct_ov96_021EF610 {
    struct PokeathlonCourseData *data;
    BgConfig *unk_4;
    NARC *unk_8;
    enum HeapID unk_C;
    SpriteSystem *unk_10;
    SpriteManager *unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 filler_23;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    struct Ov98TextSys *textSys;
    Ov96SubBg *unk_34;
    ManagedSprite *sprites[4];
} UnkStruct_ov96_021EF610;

// sizeof(UnkStruct_ov96_021EF610) == 0x48

#endif // POKEHEARTGOLD_OVERLAY_96_UNK_STRUCT_OV96_021_EF610_H
