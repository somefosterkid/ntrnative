/* ov56_02211ECC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov56_02211EA4(void);

s32 ov56_02211ECC(s32 arg0) {
    if (ov56_02211EA4() != 0) {
        return 1;
    }
    if ((arg0 == 1) || (arg0 == 8)) {
        return 1;
    }
    return 0;
}
