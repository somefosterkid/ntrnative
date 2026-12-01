#ifndef POKEHEARTGOLD_OVERLAY_41_UNK_STRUCT_OV22_02256BAC_H
#define POKEHEARTGOLD_OVERLAY_41_UNK_STRUCT_OV22_02256BAC_H

#include "global.h"

struct BgConfig;
struct NARC;
struct Options;
struct SpriteList;
struct SpriteResourceCollection;

// UnkStruct_ov22_02256BAC: the 0x28-byte argument block of ov41_0224AA08 (built by ov41_02247598).
// unk_20 is the caller's UnkStruct_02095C60 (an anonymous local type, passed on to ov41_0224B118).
typedef struct UnkStruct_ov22_02256BAC {
    struct BgConfig *unk_00;
    struct SpriteList *unk_04;
    struct SpriteResourceCollection **unk_08;
    const struct Options *options;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    void *unk_20;
    struct NARC *unk_24;
} UnkStruct_ov22_02256BAC;

// sizeof(UnkStruct_ov22_02256BAC) == 0x28 on DS

#endif // POKEHEARTGOLD_OVERLAY_41_UNK_STRUCT_OV22_02256BAC_H
