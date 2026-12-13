/* ov56_02212B3C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"

#include "../notwin/ov56_0221257C.h"

s32 sub_0201BD70(u8);
extern WindowTemplate ov56_022162F8;

s32 ov56_02212B3C(UnkStruct_ov56_02212B3C *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_178) == 0) {
        arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_022162F8, 0x1D9U, 0xBU, 0x36U);
        arg0->unk_3B0 = 2;
    }
    return arg1;
}
