/* ov56_022144DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_comm_manager.h"
#include "system.h"

#include "../notwin/ov56_02214470.h"
#include "dpcall/sub_020331C4.h"

s32 ov56_022144DC(UnkStruct_ov56_022144DC *arg0, s32 arg1) {
    if (3 & gSystem.pressedKeys) {
        arg0->unk_3B4 = 8;
        arg0->unk_3B0 = 0x22;
        sub_020331C4();
    }
    return arg1;
}
