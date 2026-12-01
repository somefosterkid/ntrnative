#include "global.h"

#include "overlay_102_easy_chat_app.h"
#include "touchscreen.h"

extern u32 ov102_021EC600;

u32 ov102_021E839C(const EasyChatApp *param_1);

u32 ov102_021E839C(const EasyChatApp *param_1) {
    s32 iVar1;

    iVar1 = TouchscreenHitbox_FindRectAtTouchNew((TouchscreenHitbox *)&ov102_021EC600);
    if (iVar1 == -1) {
        return 0;
    }
    switch (iVar1) {
    case 0:
        return 1;
    case 1:
        if (param_1->mode == 0) {
            return 0;
        }
        break;
    case 2:
        if (param_1->mode == 1) {
            return 0;
        }
        break;
    }
    return 2;
}
