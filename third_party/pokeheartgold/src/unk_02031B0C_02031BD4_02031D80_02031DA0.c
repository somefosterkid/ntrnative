#include "global.h"

#include "unk_02031B0C.h"

s32 sub_02032588(u16 *, u8 *, u16);

void sub_02031DA0(u8 *arg0, ApricornJuiceRanks *arg1);

void sub_02031DA0(u8 *arg0, ApricornJuiceRanks *arg1) {
    u8 sp4[12];
    u8 sp0;
    void *var_r3;
    s32 var_r4;
    s32 var_r5;
    s32 var_r7;
    s32 var_r0;
    u8 temp_r0;
    u8 temp_r2;
    u8 temp_r3;
    u8 temp_r4;
    void *temp_ip;
    void *var_r0_2;
    void *var_r1;
    void *var_r1_2;

    MI_CpuFill8(arg1, 0U, sizeof(ApricornJuiceRanks));
    MI_CpuFill8(&sp4[2], 0U, 0xAU);
    var_r0 = 0;
    sp0 = 0;
    var_r1 = &sp4[2];
    do {
        temp_r2 = *(u8 *)((u8 *)(arg0 + var_r0) + 3);
        *(s8 *)var_r1 = var_r0;
        *(u8 *)((u8 *)var_r1 + 1) = temp_r2;
        if (temp_r2 != 0) {
            sp0++;
        }
        var_r0 += 1;
        var_r1 += 2;
    } while ((s32)var_r0 < 5);
    if (sp0 != 0) {
        var_r0_2 = &sp4[2];
        var_r7 = 0;
        temp_ip = var_r0_2;
        do {
            var_r5 = var_r7 + 1;
            if (var_r5 < 5) {
                var_r1_2 = temp_ip + (var_r5 * 2);
                do {
                    temp_r4 = *(u8 *)((u8 *)var_r1_2 + 1);
                    temp_r3 = *(u8 *)((u8 *)var_r0_2 + 1);
                    if (((u32)temp_r3 <= (u32)temp_r4) && ((temp_r3 != temp_r4) || ((u32) * (u8 *)var_r0_2 >= (u32) * (u8 *)var_r1_2))) {
                        *(u8 *)(sp4) = (u8) * (u8 *)var_r0_2;
                        *(u8 *)((u8 *)(sp4) + 1) = (u8) * (u8 *)((u8 *)var_r0_2 + 1);
                        *(u8 *)var_r0_2 = (u8) * (u8 *)var_r1_2;
                        *(u8 *)((u8 *)var_r0_2 + 1) = (u8) * (u8 *)((u8 *)var_r1_2 + 1);
                        *(u8 *)var_r1_2 = (u8) * (u8 *)(sp4);
                        *(u8 *)((u8 *)var_r1_2 + 1) = (u8) * (u8 *)((u8 *)(sp4) + 1);
                    }
                    var_r1_2 += 2;
                    var_r5 += 1;
                } while (var_r5 < 5);
            }
            var_r7 += 1;
            var_r0_2 += 2;
        } while (var_r7 < 5);
    }
    var_r4 = 0;
    var_r3 = &sp4[2];
    var_r5 = sp4[11];
    do {
        arg1->order[var_r4] = (u8) * (u8 *)var_r3;
        if (var_r5 == *(u8 *)((u8 *)var_r3 + 1)) {
            arg1->topCount++;
        }
        var_r4 += 1;
        var_r3 += 2;
    } while (var_r4 < 5);
    arg1->rankCount = sp0;
    switch (sp0) {
    case 0:
        arg1->ranks[0].flavor = 6;
        return;
    case 1:
        sub_02032588(&arg1->ranks[0].raw, &sp4[2], 0);
        arg1->ranks[1].flavor = 6;
        break;
    case 2:
        sub_02032588(&arg1->ranks[0].raw, &sp4[2], 0);
        sub_02032588(&arg1->ranks[1].raw, &sp4[4], 1);
        arg1->ranks[2].flavor = 6;
        break;
    case 3:
        sub_02032588(&arg1->ranks[0].raw, &sp4[2], 0);
        sub_02032588(&arg1->ranks[1].raw, &sp4[4], 1);
        sub_02032588(&arg1->ranks[2].raw, &sp4[6], 2);
        break;
    case 4:
    case 5:
        if ((s32)(sp4[3] - sp4[9]) <= 0xC) {
            arg1->ranks[0].flavor = 5;
            arg1->ranks[0].value = sp4[3];
            arg1->ranks[1].flavor = 6;
            arg1->ranks[1].value = sp4[5];
            arg1->ranks[2].flavor = 6;
            arg1->ranks[2].value = sp4[7];
            arg1->rankCount = 1;
            temp_r0 = sp4[3];
            if ((u32)temp_r0 > 0x14U) {
                arg1->ranks[0].tier = 3;
            } else {
                if ((u32)temp_r0 > 7U) {
                    arg1->ranks[0].tier = 2;
                } else {
                    arg1->ranks[0].tier = 1;
                }
            }
        } else {
            sub_02032588(&arg1->ranks[0].raw, &sp4[2], 0);
            sub_02032588(&arg1->ranks[1].raw, &sp4[4], 1);
            if (sp0 == 4) {
                sub_02032588(&arg1->ranks[2].raw, &sp4[10], 2);
            } else {
                arg1->ranks[2].flavor = 5;
                arg1->ranks[2].tier = 1;
                arg1->ranks[2].value = sp4[7];
            }
        }
        break;
    }
    arg1->rankCount = sp0;
    return;
}
