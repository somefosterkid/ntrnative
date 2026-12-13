/* GetMoveDisplayData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 GetMoveDisplayData(s32 arg0, s32 arg1) {
    s32 var_r1;

    var_r1 = arg1;
    if (var_r1 >= 2) {
        var_r1 -= 2;
    }
    return arg0 + 0x68 + (0x118 * var_r1);
}
