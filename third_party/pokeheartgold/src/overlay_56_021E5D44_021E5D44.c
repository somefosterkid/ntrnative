#include "global.h"

#include "overlay_56.h"
#include "system.h"
#include "touchscreen.h"

u32 ov56_021E5D44(MailViewerApp *param_1);

u32 ov56_021E5D44(MailViewerApp *param_1) {
    BOOL BVar1;

    if (param_1->unkA == 1) {
        BVar1 = System_GetTouchHeld();
        if (BVar1 != 0) {
            return 0;
        }
        if (gSystem.heldKeys != 0) {
            if (param_1->unk34 != NULL) {
                param_1->unk34(param_1);
            }
            param_1->unkA = 0;
            return 1;
        }
    } else {
        if (gSystem.heldKeys != 0) {
            return 0;
        }
        BVar1 = System_GetTouchHeld();
        if (BVar1 != 0) {
            if (param_1->unk38 != NULL) {
                param_1->unk38(param_1);
            }
            param_1->unkA = 1;
            return 0;
        }
    }
    return 0;
}
