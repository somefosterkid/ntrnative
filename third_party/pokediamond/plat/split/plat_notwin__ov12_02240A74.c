/* ov12_02240A74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

u32 ov12_02240A74(u32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 var_r4;

    var_r4 = 0;
    switch (arg1) {                                 /* switch 1 */
    case 0:                                         /* switch 1 */
        if (arg4 == 1) {
            var_r4 += 3;
        }
        break;
    case 1:                                         /* switch 1 */
        if (arg4 == 2) {
            var_r4 += 3;
        }
        break;
    case 2:                                         /* switch 1 */
        if (arg4 == 4) {
            var_r4 += 3;
        }
        break;
    case 3:                                         /* switch 1 */
        if (arg4 == 3) {
            var_r4 += 3;
        }
        break;
    }
    if ((arg5 != 0) && (arg4 != arg5)) {
        var_r4 += 8;
    }
    if (arg3 != -1) {
        if ((arg2 & 1) != (1 & arg3)) {
            var_r4 += 2;
        }
        if ((s32) (arg2 - arg3) >= 8) {
            var_r4 += 5;
        }
    }
    switch (arg0) {                                 /* switch 2 */
    case 3:                                         /* switch 2 */
        break;
    case 0:                                         /* switch 2 */
        var_r4 *= 2;
        break;
    case 1:                                         /* switch 2 */
        var_r4 *= 2;
        break;
    case 2:                                         /* switch 2 */
        var_r4 += (s32) (var_r4 + (var_r4 >> 0x1F)) >> 1;
        break;
    }
    return var_r4;
}
