/* ov17_021D98F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "yes_no_touch_menu.h"

#include "../notwin/ov17_021D970C.h"

u32 ov17_021D98F0(UnkStruct_ov17_021D98F0 *arg0) {
    u32 temp_r0;

    temp_r0 = YesNoTouchMenu_ProcessInput(arg0->unk_6A4);
    switch (temp_r0) {                              /* irregular */
    default:
        return temp_r0;
    case 0:
        return 4U;
    case 1:
        return 8U;
    case 2:
        return 9U;
    }
}
