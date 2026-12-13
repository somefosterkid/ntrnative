/* ov06_02242F54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "menu.h"
#include "system.h"

#include "../notwin/ov06_02242EC0.h"

s32 ov06_02242F14(void *, s32);
s32 ov06_02243080(void *, s32, s32);
extern WindowTemplate ov06_02250C40;

void ov06_02242F54(UnkStruct_ov06_02242F54 *arg0) {
    u32 temp_r0;

    if (4 & gSystem.pressedKeys) {
        arg0->unk_5F = 1U;
        return;
    }
    temp_r0 = ListMenu_ProcessInput(arg0->unk_88);
    switch (temp_r0) {                              /* irregular */
    case -2:
        if (arg0->unk_5F == 1) {
            arg0->unk_5F = 0U;
        }
        ov06_02242F14(arg0, 0);
        return;
    default:
        if (arg0->unk_5F == 1) {
            arg0->unk_60 = (s16) temp_r0;
            arg0->unk_64 = Menu_MakeYesNoChoice(arg0->unk_00->unk_08, &ov06_02250C40, 0x3D9U, 0xBU, 4U);
            ov06_02243080(arg0, 0x24, 0);
            ov06_02242F14(arg0, 2);
        }
        /* fallthrough */
    case -1:
        return;
    }
}
