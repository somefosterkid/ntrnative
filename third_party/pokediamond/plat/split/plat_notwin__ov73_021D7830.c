/* ov73_021D7830: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay083/ov83_0223D4CC.h"

#include "../notwin/ov73_021D769C.h"

s32 ov73_021D90D0(s32, s32, s32, s32);

s32 ov73_021D7830(s32 arg0, UnkStruct_ov73_021D7830 *arg1) {
    if (ov83_0223D570(arg1->unk_1424) == 0) {
        ov73_021D90D0(0x16, 0, 0, arg1->unk_1424);
    }
    return arg1->unk_0C + 1;
}
