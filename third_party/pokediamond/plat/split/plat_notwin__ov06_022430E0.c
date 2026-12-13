/* ov06_022430E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 EternaGym_UpdateHandPropRotation(s32, s32, s32);

void ov06_022430E0(s32 arg0) {
    EternaGym_UpdateHandPropRotation(arg0, 6, 0);
    EternaGym_UpdateHandPropRotation(arg0, 7, 1);
    EternaGym_UpdateHandPropRotation(arg0, 9, 2);
    EternaGym_UpdateHandPropRotation(arg0, 9, 3);
    EternaGym_UpdateHandPropRotation(arg0, 9, 4);
    EternaGym_UpdateHandPropRotation(arg0, 0x14, 5);
    EternaGym_UpdateHandPropRotation(arg0, 0xB, 6);
}
