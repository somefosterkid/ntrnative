/* ov17_021D90A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov17_021DC304(s32, s32);
s32 ov17_021DC538(s32, s32, s32 *, s32, s32);
extern s32 ov17_021D9160;
extern s32 ov17_021D9180;
extern s32 ov17_021D91A0;
extern s32 ov17_021D91C0;
extern s32 ov17_021D91F4;

void ov17_021D90A8(s32 arg0) {
    ov17_021DC304(arg0 + 0x4D4, arg0);
    ov17_021DC538(arg0 + 0x4D4, 0, &ov17_021D9180, arg0, 0);
    ov17_021DC538(arg0 + 0x4D4, 1, &ov17_021D91A0, arg0, 0);
    ov17_021DC538(arg0 + 0x4D4, 2, &ov17_021D91C0, arg0, 0);
    ov17_021DC538(arg0 + 0x4D4, 3, &ov17_021D91F4, arg0, 0);
    ov17_021DC538(arg0 + 0x4D4, 4, &ov17_021D9160, arg0, 0);
}
