/* FieldEffectRenderer_IsInvalid: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 FieldEffectRenderer_IsInvalid(s32 *arg0) {
    if (*arg0 == 0x20) {
        return 1;
    }
    return 0;
}
