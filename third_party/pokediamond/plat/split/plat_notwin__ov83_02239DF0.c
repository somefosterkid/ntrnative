/* ov83_02239DF0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"

#include "../notwin/ov83_02239DF0.h"

void ov83_0222FA44(s32, s32);

s32 ov04_021D80E0(s32);
s32 ov04_021DD718(s32 *, s32 *);
extern UnkStruct_ov83_02239DF0_1 ov83_0223CADC;

s32 ov83_02239DF0(UnkStruct_ov83_02239DF0 *arg0) {
    s32 sp4;
    s32 sp0;

    ov04_021DD718(&sp0, &sp4);
    arg0->unk_2610 = ov04_021D80E0(0 - sp0);
    arg0->unk_2614 = (s32) (0 - sp0);
    arg0->unk_2618 = sp4;
    arg0->unk_260C = 1;
    ov83_0223CADC.unk_0C = 0;
    ov83_0222FA44((s32) arg0, 0);
    return 0x100E;
}
