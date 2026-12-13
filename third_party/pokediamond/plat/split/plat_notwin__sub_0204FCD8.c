/* sub_0204FCD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 sub_02050094(s32 *, s32);
extern s32 sFieldCommMan;
extern s32 sub_02050D54;

void sub_0204FCD8(void) {
    if (sFieldCommMan != 0) {
        sub_02050094(&sub_02050D54, 3);
    }
}
