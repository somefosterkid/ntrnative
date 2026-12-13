/* o12: D/P layout of the contest work struct (Platinum UnkStruct_ov17_0224DF54) the ov12 acting/dance steps use (asm offsets) */
#ifndef DP_NOTWIN_OV12_02230A98_H
#define DP_NOTWIN_OV12_02230A98_H

#include <nitro.h>
#include "bg_window.h"
#include "palette.h"
#include "sprite_system.h"

typedef struct UnkStruct_ov12_02230A98_6 {
    u8 unk_00[0x58];
    SpriteSystem *unk_58;
    SpriteManager *unk_5C;
    BgConfig *unk_60;
    u8 unk_64[0x90 - 0x64];
    PaletteData *unk_90;
    u8 unk_94[0xD8 - 0x94];
    ManagedSprite *unk_D8[68];
} UnkStruct_ov12_02230A98_6;

typedef struct UnkStruct_ov12_02230A98_7 {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 contestPlacement;
    u8 padding_09[3];
} UnkStruct_ov12_02230A98_7;

typedef struct Contest {
    struct Pokemon *unk_00[4];
    u8 unk_10[0x11C - 0x10];
    u8 unk_11C;
    u8 unk_11D;
    u8 unk_11E;
    u8 unk_11F;
    u8 unk_120;
    u8 unk_121[0x123 - 0x121];
    u8 unk_123;
    u8 unk_124[0x127 - 0x124];
    u8 unk_127;
    UnkStruct_ov12_02230A98_7 unk_128[4];
    u8 unk_158[0x15C - 0x158];
    void *chatotCry[4];
    void *unk_16C;
    u8 unk_170;
    u8 unk_171;
    u8 unk_172[4];
    u8 unk_176[0x1988 - 0x176];
    struct Options *unk_1988;
} UnkStruct_ov12_02230A98_1;

typedef struct UnkStruct_ov12_02230A98_4 {
    u8 unk_00[5];
    u8 unk_05[4];
    u8 unk_09[0x18 - 0x09];
    u32 unk_18;
    u8 unk_1C[0x30 - 0x1C];
} UnkStruct_ov12_02230A98_4;

typedef struct UnkStruct_ov12_02230A98_5 {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08_0 : 1;
    u8 unk_08_1 : 1;
    u8 unk_08_2 : 1;
    u8 : 5;
    u8 unk_09;
} UnkStruct_ov12_02230A98_5;

typedef struct UnkStruct_ov12_02230A98 {
    UnkStruct_ov12_02230A98_1 *unk_00;
    u8 unk_04[0x14 - 0x4];
    UnkStruct_ov12_02230A98_6 unk_14;
    u8 unk_1FC[0xAD0 - 0x1FC];
    UnkStruct_ov12_02230A98_4 unk_AD0;
    u8 unk_B00[0x110C - 0xB00];
    u16 *unk_110C;
    u8 unk_1110[0x1130 - 0x1110];
    void *unk_1130;
    u8 unk_1134[4];
    u64 unk_1138;
    u8 unk_1140[0x1158 - 0x1140];
    u8 unk_1158[0x1B98 - 0x1158];
    UnkStruct_ov12_02230A98_5 unk_1B98[8];
    u8 unk_1BE8[0x1BF0 - 0x1BE8];
    u8 unk_1BF0;
} UnkStruct_ov12_02230A98;

typedef struct UnkStruct_ov12_02230A98_2 {
    u16 unk_00;
} UnkStruct_ov12_02230A98_2;

typedef struct UnkStruct_ov12_02230A98_3 {
    u8 unk_00[4];
} UnkStruct_ov12_02230A98_3;

#endif /* DP_NOTWIN_OV12_02230A98_H */
