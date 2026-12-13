/* ov73_021D79E8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov73_021D79E8.h"

void ov73_021DB318(void *);
void ov73_021DB368(void *, void *);
s32 ov73_021D910C(s32);
s32 ov73_021DB8AC(void *, void *, s32);
s32 ov73_021D90D0(s32, void *, s32, s32);
void GF_AssertFail(void);
void ov73_021DB9F0(void *);
void ov73_021DB924(void *, void *, s32);
s32 ov73_021D908C(void);
void ov73_021D810C(UnkStruct_ov73_021D79E8 *);
void ov73_021DA884(void *, void *);
void ov73_021DAE54(void *);
void ov73_021DB008(void *);

s32 ov73_021D79E8(void *arg0, UnkStruct_ov73_021D79E8 *arg1, s32 *arg2)
{
    ov73_021DB318(arg1->unk_2D0);
    ov73_021DB368(arg1->unk_1430, arg1->unk_2D0);

    if (ov73_021D910C(arg1->unk_1424) == 0) {
        if (ov73_021DB8AC(arg1->unk_2E8, arg1->unk_142C, arg1->unk_1420) == 1) {
            if (ov73_021D90D0(0x17, NULL, 0, arg1->unk_1424) == 0) {
                GF_AssertFail();
            }

            return arg1->unk_0C;
        } else {
            ov73_021DB9F0(arg1->unk_2E8);
            ov73_021DB924(arg1->unk_2E8, arg1->unk_142C, arg1->unk_1420);
        }
    }

    ov73_021D90D0(0x1A, arg1->unk_1430, ov73_021D908C(), arg1->unk_1424);
    ov73_021D810C(arg1);
    ov73_021DA884(arg1->unk_670, arg1->unk_142C);
    ov73_021DAE54(arg1->unk_A84);
    ov73_021DB008(arg1->unk_B04);

    return arg1->unk_0C;
}
