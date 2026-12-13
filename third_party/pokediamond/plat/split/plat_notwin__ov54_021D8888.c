/* ov54_021D8888: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"

#include "../notwin/ov54_021D8888.h"

s32 ov54_021D80A0(void *);
s32 ov54_021D8F40(void *, s32);

s32 ov54_021D8888(UnkStruct_ov54_021D8888 *arg0, s32 arg1) {
    if ((arg0->unk_4A58 != 0) && (arg0->unk_4A58 != CommSys_ConnectedCount())) {
        arg0->unk_4A58 = 0;
    }
    arg0->unk_350 = (s32) (arg0->unk_350 + 1);
    if (((s32) arg0->unk_350 > 0x3C) && (arg0->unk_4A58 == 0)) {
        arg0->unk_344 = 0;
        if (CommSys_CurNetId() == 0) {
            ov54_021D8F40(arg0, 1);
        }
    }
    ov54_021D80A0(arg0);
    return arg1;
}
