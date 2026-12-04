#ifndef POKEHEARTGOLD_OVERLAY_48_UNK_STRUCT_OV69_0225CA7C_H
#define POKEHEARTGOLD_OVERLAY_48_UNK_STRUCT_OV69_0225CA7C_H

#include "global.h"
#include "field/field_3d_model.h"

typedef struct UnkStruct_ov69_0225CA7C_sub1_sub1 {
    s16 unk_00;
    s16 unk_02;
    MtxFx33 unk_04;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
} UnkStruct_ov69_0225CA7C_sub1_sub1;

typedef struct UnkStruct_ov69_0225CA7C_sub1 {
    u32 unk_00;
    UnkStruct_ov69_0225CA7C_sub1_sub1 unk_04[1024];
} UnkStruct_ov69_0225CA7C_sub1;

typedef struct UnkStruct_ov69_0225CA7C {
    UnkStruct_ov69_0225CA7C_sub1 unk_00;
    VecFx32 unk_B804;
    Field3dObject unk_B810[3];
    Field3dModel unk_B978[3];
} UnkStruct_ov69_0225CA7C;

#endif
