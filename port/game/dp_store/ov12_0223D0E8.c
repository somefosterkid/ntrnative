/* ov12_0223D0E8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fx/fx_const.h"
#include "sprite.h"
#include "sprite_system.h"

typedef struct UnkStruct_ov12_0223D0E8_1 {
    u8 unk_00[2];
    u8 unk_02;
    u8 unk_03;
    u8 unk_04[2];
    u8 unk_06;
    u8 unk_07;
} UnkStruct_ov12_0223D0E8_1;
typedef struct UnkStruct_ov12_0223D0E8_2 {
    u8 unk_00[0x153]; // 0x123 on the DS
    u8 unk_123;
} UnkStruct_ov12_0223D0E8_2;
typedef struct UnkStruct_ov12_0223D0E8_4 {
    u8 unk_00[0x90]; // 0x58 on the DS (UnkStruct_ov17_0224DF54_t.unk_14)
    SpriteSystem *unk_58;
    SpriteManager *unk_5C;
    u8 unk_60[0x160 - 0xA0]; // 0xD8 - 0x60 on the DS
    ManagedSprite *unk_D8[0x44];
} UnkStruct_ov12_0223D0E8_4;

typedef struct UnkStruct_ov12_0223D0E8 {
    UnkStruct_ov12_0223D0E8_2 *unk_00;
    u8 unk_04[0x28 - 0x08]; // 0x14 - 0x04 on the DS
    UnkStruct_ov12_0223D0E8_4 unk_14;
    u8 unk_1FC[0x1075 - 0x28 - sizeof(UnkStruct_ov12_0223D0E8_4)]; // 0xAD5 - 0x1FC on the DS
    u8 unk_AD5[8];
} UnkStruct_ov12_0223D0E8;

void ov12_0223C52C(UnkStruct_ov12_0223D0E8_4 *arg0, SpriteSystem *arg1, SpriteManager *arg2, int arg3, int arg4, int arg5, int arg6, int arg7);
extern const u8 ov12_022461DC[];

BOOL ov12_0223D0E8(UnkStruct_ov12_0223D0E8 *arg0, int arg1, const UnkStruct_ov12_0223D0E8_1 *arg2) {
    int v0;
    int v1, v2;

    v0 = (arg2->unk_02 == arg1) ? 0 : 1;
    v1 = arg2->unk_06 << 3;
    v2 = ov12_022461DC[arg2->unk_07];

    {
    s16 v6, v7;
    int v8;

    for (v8 = 0; v8 < 0x44; v8++) {
        if (arg0->unk_14.unk_D8[v8] != NULL) {
            Sprite_GetPositionXYWithSubscreenOffset2(arg0->unk_14.unk_D8[v8], &v6, &v7, 256 * FX32_ONE);

            if ((v6 == v1) && (v7 == v2) && (ManagedSprite_GetActiveAnim(arg0->unk_14.unk_D8[v8]) != 2)) {
                return FALSE;
            }
        }
    }
    }

    ov12_0223C52C(&arg0->unk_14, arg0->unk_14.unk_58, arg0->unk_14.unk_5C, v0, arg2->unk_03, v1, v2, arg2->unk_07);

    if ((arg2->unk_07 == 0) && (v0 == 1)) {
        v1 += 0x80;
        v2 = ov12_022461DC[arg0->unk_AD5[arg0->unk_00->unk_123]];

        ov12_0223C52C(&arg0->unk_14, arg0->unk_14.unk_58, arg0->unk_14.unk_5C, 2, arg2->unk_03, v1, v2, arg0->unk_AD5[arg0->unk_00->unk_123]);
    }

    return TRUE;
}
