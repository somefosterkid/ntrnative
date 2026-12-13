/* ov06_0224ED7C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0224ED14.h"

void ov06_0224EA5C(UnkStruct_ov06_0224ED7C *arg0);

void ov06_0224ED7C(void *arg0, void *arg1, UnkStruct_ov06_0224ED7C *arg2)
{
    int i;
    for (i = 0; i < 2; i++) {
        ov06_0224EA5C(&arg2[i]);
    }
}
