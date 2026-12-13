/* ov06_02242F1C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "list_menu.h"

#include "../notwin/ov06_02242EC0.h"

s32 ov06_02242F14(void *, s32);

void ov06_02242F1C(UnkStruct_ov06_02242F1C *arg0) {
    u32 temp_r0;

    temp_r0 = ListMenu_ProcessInput(arg0->unk_88);
    switch (temp_r0) {                              /* irregular */
    case -2:
        ov06_02242F14(arg0, 4);
        return;
    default:
        arg0->unk_60 = (s16) temp_r0;
        ov06_02242F14(arg0, 1);
        /* fallthrough */
    case -1:
        return;
    }
}
