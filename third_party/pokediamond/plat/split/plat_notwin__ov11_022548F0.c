/* ov11_022548F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 SendMessage(s32, s32, s32, s32 *, s32);

void ov11_022548F0(s32 arg0, s32 arg1) {
    s32 sp4;

    sp4 = 1;
    SendMessage(arg0, 1, arg1, &sp4, 4);
}
