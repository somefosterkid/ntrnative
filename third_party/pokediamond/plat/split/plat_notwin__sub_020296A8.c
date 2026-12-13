/* sub_020296A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_020296A8.h"

s32 sub_02029774(void *, void *);
s32 sub_020297E4(void *, void *);
s32 sub_02029808(void *, void *);
s32 sub_02029860(void *, void *);
s32 sub_02029868(void *, void *);

void sub_020296A8(void *arg0, void *arg1) {
    u8 *var_r5;
    u32 var_r7;
    u8 temp_r0;
    u8 *var_r4;
    UnkStruct_sub_020296A8 *var_r6;

    var_r6 = arg0;
    var_r4 = arg1;
    var_r7 = 0;
    var_r5 = &var_r6->unk_1C;
    do {
        memset(var_r4, 0, 0x3AU);
        temp_r0 = var_r6->unk_1C;
        switch (temp_r0) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 11:
            sub_02029774(var_r5, var_r4);
            break;
        case 6:
            sub_020297E4(var_r5, var_r4);
            break;
        case 7:
        case 9:
        case 15:
            sub_02029808(var_r5, var_r4);
            break;
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
            sub_02029860(var_r5, var_r4);
            break;
        case 13:
            sub_02029868(var_r5, var_r4);
            break;
        }
        var_r7 += 1;
        var_r4 += 0x3A;
        var_r6 += 1;
        var_r5 += 0x2A;
    } while (var_r7 < 2U);
}
