/* ov55_021D93DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov55_021D7C20.h"

s32 ov55_021D93DC(UnkStruct_ov55_021D93DC *arg0, s32 arg1) {
    if (3 & gSystem.pressedKeys) {
        arg0->unk_3B0 = 6;
    }
    return arg1;
}
