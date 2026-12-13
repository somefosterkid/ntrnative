/* ov54_021D87B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov54_021D87B0.h"

s32 ov54_021D80A0(void *);
s32 ov54_021D8C90(void *, s32, s32);

s32 ov54_021D87B0(UnkStruct_ov54_021D87B0 *arg0, s32 arg1) {
    ov54_021D8C90(arg0, 9, 0);
    arg0->unk_344 = 0x12;
    ov54_021D80A0(arg0);
    return arg1;
}
