#include "global.h"

#include "overlay_102_easy_chat_app.h"
#include "system.h"
#include "touchscreen.h"

u32 ov102_021E7A58(EasyChatApp *param_1, void *unused1);

u32 ov102_021E7A58(EasyChatApp *param_1, void *unused1) {
    BOOL BVar1;

    if (param_1->unk_74 == 1) {
        BVar1 = System_GetTouchHeld();
        if (BVar1 != 0) {
            return 0;
        }
        if (gSystem.heldKeys != 0) {
            param_1->touchedButtonIndex = 4;
            param_1->unk_74 = 0;
            return 0;
        }
    } else {
        if (gSystem.heldKeys != 0) {
            return 0;
        }
        BVar1 = System_GetTouchHeld();
        if (BVar1 != 0) {
            param_1->unk_74 = 1;
            return 0;
        }
    }
    return 0;
}
