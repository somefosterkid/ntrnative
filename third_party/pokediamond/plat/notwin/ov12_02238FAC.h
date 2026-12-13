/* o12: D/P layout of the structs ov12_02238FAC uses (asm offsets) */
#ifndef DP_NOTWIN_OV12_02238FAC_H
#define DP_NOTWIN_OV12_02238FAC_H

#include <nitro.h>
#include "ov12_02230A98.h"

typedef struct UnkStruct_ov12_02238FAC {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04[0x1A - 0x4];
    s16 unk_1A;
    s16 unk_1C;
    s16 unk_1E;
    u8 unk_20[0x28 - 0x20];
    u32 unk_28_0 : 1;
    u32 unk_28_1 : 1;
    u32 : 30;
} UnkStruct_ov12_02238FAC;

/* Platinum UnkStruct_ov17_02246F24 (the move-effect judge work) as far as the ov12 effect steps read it */
typedef struct UnkStruct_ov12_02238E24 {
    UnkStruct_ov12_02230A98_1 *unk_00;
    u8 unk_04[0x231 - 0x4];
    u8 unk_231[4];
} UnkStruct_ov12_02238E24;

#endif /* DP_NOTWIN_OV12_02238FAC_H */
