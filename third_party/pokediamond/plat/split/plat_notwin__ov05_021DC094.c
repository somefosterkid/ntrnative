/* ov05_021DC094: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov05_021DC06C(s32, s32);

void ov05_021DC094(s32 arg0) {
    s32 var_r4;

    if (arg0 != 0) {
        var_r4 = 0;
        do {
            ov05_021DC06C(arg0, var_r4);
            var_r4 += 1;
        } while (var_r4 < 0xB);
    }
}
