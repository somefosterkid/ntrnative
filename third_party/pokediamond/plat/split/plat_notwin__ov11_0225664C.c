/* ov11_0225664C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 SendMessage(s32, s32, s32, s32 *, s32);

void ov11_0225664C(s32 arg0) {
    s32 sp4;

    sp4 = 0x3D;
    SendMessage(arg0, 1, 0, &sp4, 4);
}
