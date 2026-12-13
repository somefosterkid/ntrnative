/* o12e: D/P layout of the visual competition work (Platinum UnkStruct_ov17_02247A48) and its mon zoom-in task (UnkStruct_ov17_02248AA4), asm offsets */
#ifndef DP_NOTWIN_OV12_0223ABD4_H
#define DP_NOTWIN_OV12_0223ABD4_H

#include <nitro.h>
#include "overlay022/struct_ov22_0225B1BC_decl.h"
#include "ov12_02230A98.h"
#include "ov12_02233A8C.h"

typedef struct UnkStruct_ov12_0223ABD4_1 {
    UnkStruct_ov22_0225B1BC *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_ov12_0223ABD4_1;

typedef struct UnkStruct_ov12_0223ABD4_2 {
    struct Contest *unk_00;
    u8 unk_04[0x0C - 0x04];
    UnkStruct_ov12_02233A8C_2 *unk_0C;
    u8 unk_10[0xF20 - 0x10];
    UnkStruct_ov12_0223ABD4_1 unk_F20[4];
} UnkStruct_ov12_0223ABD4_2;

typedef struct UnkStruct_ov12_0223ABD4 {
    UnkStruct_ov12_0223ABD4_2 *unk_00;
    fx32 unk_04;
    fx32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 contestantID;
} UnkStruct_ov12_0223ABD4;

#endif /* DP_NOTWIN_OV12_0223ABD4_H */
