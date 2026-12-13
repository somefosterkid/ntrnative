/* ov73_021DA234: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov73_021DA1D8.h"

s32 ov73_021DA4AC(void *);
void GF_AssertFail(void);

void ov73_021DA234(UnkStruct_ov73_021DA234 *arg0) {
    if (arg0->unk_28 != 0) {
        GF_AssertFail();
    }
    ov73_021DA4AC(arg0);
    memset(arg0, 0, 0x34U);
}
