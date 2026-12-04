#include "global.h"

#include "overlay_48_unk_struct_ov69_0225ce64.h"

u32 ov48_02259BBC(const UnkStruct_ov69_0225CA7C *param0);
void ov48_022598CC(const UnkStruct_ov69_0225D71C *param0, VecFx32 *param1);
void ov48_02259B3C(const UnkStruct_ov69_0225CA7C *param0, VecFx32 *param1, int param2);
u32 ov48_02259B68(const UnkStruct_ov69_0225CA7C *param0, int param1);
void ov48_02258F0C(VecFx32 *param0);
u32 ov48_022592E0(const VecFx32 *param0, const VecFx32 *param1);

u32 ov48_022591D8(const UnkStruct_ov69_0225CE64 *arg0);

u32 ov48_022591D8(const UnkStruct_ov69_0225CE64 *arg0) {
    VecFx32 pos1;
    VecFx32 pos2;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 count;
    u32 sp8;
    s32 sp4;
    s32 sp0;
    s32 dist;
    s32 temp;
    s32 temp2;
    s32 var_r6;
    u32 i;
    u32 var_r7;

    count = ov48_02259BBC(&arg0->unk_288);
    ov48_022598CC(&arg0->unk_1DC, &pos1);
    sp4 = (s16)(pos1.x - 0x80);
    sp0 = (s16)(pos1.x + 0x80);
    var_r6 = (s16)(pos1.y - 0x80);
    sp18 = (s16)(pos1.y + 0x80);
    dist = sp18 - var_r6;
    if (dist < 0) {
        dist = -dist;
    }
    if (dist > 0x100) {
        var_r6 = (s16)pos1.y;
        sp18 = var_r6;
        if (var_r6 > 0) {
            sp14 = var_r6 - 0x10000;
            sp10 = sp14;
        } else {
            sp14 = var_r6 + 0x10000;
            sp10 = sp14;
        }
        var_r6 -= 0x80;
        sp18 += 0x80;
        sp14 -= 0x80;
        sp10 += 0x80;
    } else {
        sp14 = var_r6;
        sp10 = sp18;
    }
    var_r7 = 0x100;
    sp8 = count;
    for (i = 0; i < count; i++) {
        ov48_02259B3C(&arg0->unk_288, &pos2, i);
        temp = ov48_02259B68(&arg0->unk_288, i);
        if (pos2.x > sp4 && pos2.x < sp0 && ((pos2.y > var_r6 && pos2.y < sp18) || (pos2.y > sp14 && pos2.y < sp10)) && temp != 3) {
            ov48_02258F0C(&pos1);
            ov48_02258F0C(&pos2);
            temp2 = ov48_022592E0(&pos1, &pos2);
            if (temp2 < var_r7) {
                var_r7 = temp2;
                sp8 = i;
            }
        }
    }
    return sp8;
}
