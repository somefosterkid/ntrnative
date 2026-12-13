/* o12b: D/P layout of the contest results work (Platinum UnkStruct_ov17_0224FCA0) and its confetti task (UnkStruct_ov17_02251070), asm offsets */
#ifndef DP_NOTWIN_OV12_02242D3C_H
#define DP_NOTWIN_OV12_02242D3C_H
#include "ov12_02230A98.h"
#include "ov12_02233A8C.h"

typedef struct UnkStruct_ov12_02242D3C_3 {
    UnkStruct_ov12_02230A98_7 unk_00[4];
    u8 unk_30[4];
    u8 unk_34;
    u8 unk_35[4];
    s16 unk_3A[4];
    s16 unk_42[4];
    s16 unk_4A[4];
    s16 unk_52[4];
    s16 unk_5A[4];
    s16 unk_62[4];
    s16 unk_6A[4];
    s16 unk_72[4];
    s16 unk_7A[4];
    s16 unk_82[4];
    s16 unk_8A[4];
    s16 unk_92[4];
} UnkStruct_ov12_02242D3C_3;

typedef struct UnkStruct_ov12_02242D3C_4 {
    u8 unk_00;
    u8 unk_01;
    u8 winningContestantID;
    u8 unk_03[4];
} UnkStruct_ov12_02242D3C_4;
typedef struct UnkStruct_ov12_02242D3C {
    struct Contest *unk_00;
    u8 unk_04[0x10 - 0x04];
    UnkStruct_ov12_02233A8C unk_10;
    u8 unk_158[0x39C - 0x158];
    UnkStruct_ov12_02242D3C_3 unk_39C;
    UnkStruct_ov12_02242D3C_4 unk_436;
    u8 unk_43D[0x85C - 0x43D];
    u8 unk_85C[0x127D - 0x85C];
    u8 unk_127D;
    u8 unk_127E;
} UnkStruct_ov12_02242D3C;
typedef struct UnkStruct_ov12_02242D3C_1 {
    UnkStruct_ov12_02242D3C *unk_00;
    ManagedSprite *unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
} UnkStruct_ov12_02242D3C_1;
typedef struct UnkStruct_ov12_02242D3C_2 {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov12_02242D3C_2;
#endif /* DP_NOTWIN_OV12_02242D3C_H */
