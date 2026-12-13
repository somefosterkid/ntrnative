/* sub_02061B0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_02061B0C.h"

void sub_02060D74(void *arg0, int arg1, int arg2, void *arg3);

void sub_02061B0C(void *arg0, s16 arg1, s16 arg2)
{
    UnkStack_sub_02061B0C sp;
    sp.unk_00 = arg1;
    sp.unk_02 = arg2;
    sub_02060D74(arg0, 3, 8, &sp);
}
