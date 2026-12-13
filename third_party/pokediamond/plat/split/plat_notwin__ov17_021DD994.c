/* ov17_021DD994: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov17_021DD6CC.h"

s32 ov17_021DD5A0(void *, s32, s32);

void ov17_021DD994(UnkStruct_ov17_021DD994 *arg0, UnkStruct_ov17_021DD994_1 *arg1) {
    arg0->unk_230 = 0x48;
    arg0->unk_234 = 0x38;
    arg0->unk_238 = 0x38;
    arg0->unk_23C = 0x40;
    arg0->unk_244 = 0x1000;
    arg0->unk_248 = 0x1000;
    arg0->unk_24C = 0x1000;
    arg0->unk_240 = 0;
    ov17_021DD5A0(arg0, arg1->unk_60, arg1->unk_64);
    arg0->unk_250 = 0x7FFF;
}
