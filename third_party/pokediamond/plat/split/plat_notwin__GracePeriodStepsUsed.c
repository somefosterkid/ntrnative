/* GracePeriodStepsUsed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0223C55C.h"

BOOL GracePeriodStepsUsed(UnkStruct_GracePeriodStepsUsed *arg0, u32 arg1)
{
    u32 n = arg1 / 10 >> 8;
    if (n > 8) {
        n = 8;
    }
    n = 8 - n;
    { u16 *p = &arg0->unk_74; if (*p >= n) { return 1; } else { return 0; } }
}
