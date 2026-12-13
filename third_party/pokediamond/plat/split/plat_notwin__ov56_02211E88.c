/* ov56_02211E88: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov56_02211E60(void);

s32 ov56_02211E88(s32 arg0) {
    if (ov56_02211E60() != 0) {
        return 1;
    }
    if (arg0 == 0xF) {
        return 1;
    }
    return 0;
}
