/* ov73_021D8A84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov73_021D8A84.h"

s32 ov73_021D9340(void *, void *, s32, u8, s32, s32, s32, s32, s32, s32);
s32 ov73_021D942C(void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern u8 ov73_021DBDD8[];

void ov73_021D8A84(UnkStruct_ov73_021D8A84 *arg0)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i > 0 && ov73_021DBDD8[i] == 8) {
            ov73_021D942C(arg0->unk_2C, &arg0->unk_168[i], 0x7A, arg0->unk_168[0].unk_04, 14 + i * 3, 13 + i * 3, 12 + i * 3, i + 0x7D0, arg0->unk_00);
        } else {
            ov73_021D9340(arg0->unk_2C, &arg0->unk_168[i], 0x7A, ov73_021DBDD8[i], 2, 14 + i * 3, 13 + i * 3, 12 + i * 3, i + 0x7D0, arg0->unk_00);
        }
    }
}
