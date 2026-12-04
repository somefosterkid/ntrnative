#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_rd_obj.h"

u32 ov96_02217E08(Ov96RdObj *param_1);

u32 ov96_02217E08(Ov96RdObj *param_1) {
    s32 iVar1;
    s32 iVar2;
    u32 uVar2;

    iVar2 = param_1->state;
    iVar1 = param_1->lastState;
    uVar2 = 0;
    if (!param_1->f27) {
        return uVar2;
    }
    {
        switch (iVar2) {
        case 0xb:
            uVar2 = 0;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 0xc:
            if ((iVar1 == 0xb) || (iVar1 == 6)) {
                uVar2 = 3;
            } else if (iVar2 == 6) {
                uVar2 = 2;
            } else {
                uVar2 = 1;
            }
            break;
        case 1:
        case 2:
        case 9:
            if ((iVar1 == 0xb) || (iVar1 == 6)) {
                uVar2 = 3;
            }
            break;
        case 0:
        case 3:
        case 4:
        case 10:
            GF_AssertFail();
            break;
        default:
            GF_AssertFail();
        }
        return uVar2;
    }
}
