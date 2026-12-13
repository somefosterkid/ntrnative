/* ov05_021F3780: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021F3780.h"

void *ov05_021F37AC(s32);
s32 ov05_021F37DC(void);

void *ov05_021F3780(s32 arg0, s32 arg1) {
    UnkStruct_ov05_021F3780 *temp_r0;

    temp_r0 = ov05_021F37AC(arg1);
    temp_r0->unk_00 = arg1;
    temp_r0->unk_08 = arg0;
    ov05_021F37DC();
    return temp_r0;
}
