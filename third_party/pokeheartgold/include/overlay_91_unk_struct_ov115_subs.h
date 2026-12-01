#ifndef POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_SUBS_H
#define POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_SUBS_H

#include "global.h"

#include "field/field_3d_model.h"

struct Sprite;

typedef struct UnkStruct_ov115_022615B0 {
    struct Sprite *unk_00[3];
    u32 unk_0C[3];
    VecFx32 unk_18[3];
    BOOL unk_3C;
} UnkStruct_ov115_022615B0;

typedef struct UnkStruct_ov115_02261574 {
    UnkStruct_ov115_022615B0 unk_00[4];
} UnkStruct_ov115_02261574;

typedef struct UnkStruct_ov115_02264D80 {
    BOOL unk_00;
    struct Sprite *unk_04;
    VecFx32 unk_08;
    s32 unk_14;
    BOOL unk_18;
} UnkStruct_ov115_02264D80;

typedef struct UnkStruct_ov115_02264C90 {
    UnkStruct_ov115_02264D80 unk_00[8];
} UnkStruct_ov115_02264C90;

typedef struct UnkStruct_ov115_02263DF8 {
    Field3dObject unk_00[3];
    Field3dModel unk_168[3];
    Field3DModelAnimation unk_198[6];
    u16 unk_210;
    u16 unk_212;
    Field3DModelAnimation unk_214[1];
    fx32 unk_228;
    u16 unk_22C;
    u16 unk_22E;
} UnkStruct_ov115_02263DF8;

#endif
