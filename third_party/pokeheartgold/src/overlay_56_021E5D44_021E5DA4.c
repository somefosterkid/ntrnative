#include "global.h"

#include "overlay_56_mail_viewer_app.h"
#include "system.h"
#include "touchscreen.h"
#include "unk_02005D10.h"

u32 ov56_021E5DA4(MailViewerApp *param_1);

u32 ov56_021E5DA4(MailViewerApp *param_1) {
    if (gSystem.newKeys != 0) {
        param_1->unkA = 0;
    } else if (System_GetTouchHeld() != 0) {
        param_1->unkA = 1;
    } else {
        return 0;
    }
    PlaySE(0x5e3);
    return 1;
}
