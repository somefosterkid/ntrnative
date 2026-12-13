/* ov17_021D9CAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "yes_no_touch_menu.h"

#include "../notwin/ov17_021D9C3C.h"

u32 ov17_021D9CAC(UnkStruct_ov17_021D9CAC *arg0) {
    u32 temp_r0;

    temp_r0 = YesNoTouchMenu_ProcessInput(arg0->unk_6A4);
    switch (temp_r0) {                              /* irregular */
    default:
        return temp_r0;
    case 0:
        return 5U;
    case 1:
        return 6U;
    case 2:
        return 7U;
    }
}
