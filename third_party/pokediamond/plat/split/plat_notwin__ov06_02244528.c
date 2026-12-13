/* ov06_02244528: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov06_02244528(u32 arg0) {
    switch (arg0) {
    case 0:
    case 4:
        return 0x81;
    case 1:
        return 0x83;
    case 2:
        return 0xCB;
    case 3:
        return 0x8F;
    default:
        return 0x81;
    }
}
