/* ov56_02214BBC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

BOOL ov56_02214BBC(u16 *arg0) {
    int i;
    for (i = 0; i < 6; i++) {
        if (arg0[i] == 0x1EF) {
            return 0;
        }
        if (arg0[i] > 0x1EF) {
            return 0;
        }
        if (arg0[i + 6] > 0x1D0) {
            return 0;
        }
    }
    return 1;
}
