/* ov17_021DBC70: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov17_021DBBB8(s32, s32 *, s32 *);
s32 ov17_021DBC08(s32, s32 *, s32 *);
s32 ov17_021DBC20(s32, s32 *, s32 *);

void ov17_021DBC70(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;

    ov17_021DBC08(arg0, &sp14, &sp10);
    ov17_021DBBB8(arg0, &spC, &sp8);
    ov17_021DBC20(arg0, &sp4, &sp0);
    *arg1 = sp8 + sp0;
    *arg2 = (sp8 + sp10) - sp0;
    *arg3 = spC + sp4;
    *arg4 = (spC + sp14) - sp4;
}
