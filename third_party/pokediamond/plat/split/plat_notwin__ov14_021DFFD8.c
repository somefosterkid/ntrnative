/* ov14_021DFFD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov14_021DFFD8.h"

s32 ov14_021DC484(s32);
s32 ov14_021E0B54(s32, void *, s32);
s32 ov14_021E0BA8(s32, void *, s32);

void ov14_021DFFD8(UnkStruct_ov14_021DFFD8 *arg0, s32 arg1) {
    if (arg0->unk_4C != 0) {
        ov14_021E0BA8(arg0->unk_48, &arg0->unk_4C, arg1);
        ov14_021E0B54(arg0->unk_48, &arg0->unk_4C, ov14_021DC484(arg0->unk_790));
    }
}
