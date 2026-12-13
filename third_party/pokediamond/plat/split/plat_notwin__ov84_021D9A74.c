/* ov84_021D9A74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov84_021D9B38(void);

s32 ov84_021D9A74(void) {
    if (ov84_021D9B38() != 0) {
        return 1;
    }
    return 0;
}
