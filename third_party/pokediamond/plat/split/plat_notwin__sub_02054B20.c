/* TileBehavior_HasReflectiveSurface: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 TileBehavior_HasReflectiveSurface(s32 arg0) {
    if ((arg0 == 0x16) || (arg0 == 0x10)) {
        return 1;
    }
    return 0;
}
