/* o12c: D/P layout of the judge-timing structs of the ov12 acting step (Platinum UnkStruct_ov17_0224E958 / _02253084) */
#ifndef DP_NOTWIN_OV12_02240B5C_H
#define DP_NOTWIN_OV12_02240B5C_H

#include <nitro.h>

typedef struct UnkStruct_ov12_02240B5C {
    union {
        struct {
            u32 unk_00[8];
            u8 unk_20[8];
            u8 unk_28[8];
        } unk_00_val1;
        struct {
            u32 unk_00;
            u8 unk_04;
            u8 unk_05;
        } unk_00_val2;
    };
    u32 unk_30;
    s16 unk_34;
    u8 unk_36;
    u8 unk_37;
    u8 unk_38;
    u8 unk_39;
} UnkStruct_ov12_02240B5C;

typedef struct UnkStruct_ov12_02240B5C_2 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov12_02240B5C_2;

typedef struct UnkStruct_ov12_02240B5C_1 {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    UnkStruct_ov12_02240B5C_2 unk_08;
} UnkStruct_ov12_02240B5C_1;

#endif /* DP_NOTWIN_OV12_02240B5C_H */
