/* o12: D/P layout of the contest sprite work struct ov12_0222F748 / ov12_02230808 use (asm offsets) */
#ifndef DP_NOTWIN_OV12_0222F748_H
#define DP_NOTWIN_OV12_0222F748_H

#include "palette.h"
#include "sprite_system.h"

typedef struct UnkStruct_ov12_0222F748 {
    u8 unk_00[0x14];
    u8 unk_14[0x28 - 0x14];
    SpriteSystem *unk_28;
    SpriteManager *unk_2C;
    u8 unk_30[0x50 - 0x30];
    PaletteData *unk_50;
    u8 unk_54[0x70 - 0x54];
    SpriteManager *unk_70;
    u8 unk_74[0xB4 - 0x74];
    u8 unk_B4[4];
} UnkStruct_ov12_0222F748;

#endif /* DP_NOTWIN_OV12_0222F748_H */
