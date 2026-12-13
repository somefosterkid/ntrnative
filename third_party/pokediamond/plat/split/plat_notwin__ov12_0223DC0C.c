/* ov12_0223DC0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

void ov12_0223DC0C(s32 arg0) {
    s32 var_r2;
    u8 *var_r3;

    var_r2 = 0;
    var_r3 = arg0 + 0x1BA0;
    do {
        var_r2 += 1;
        *var_r3 &= ~4;
        var_r3 += 0xA;
    } while (var_r2 < 8);
}
