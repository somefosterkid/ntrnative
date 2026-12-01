#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;




typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

u32 ov102_021E8FD8(const EasyChatApp *easyChatApp);








void ov102_021EBDEC(UnkStruct_ov20_021D4210 *param0) {
    u32 v0, v1, v2;

    FillWindowPixelBuffer(&param0->unk_10, 0);
    ov102_021EC11C(param0);

    v0 = ov102_021E8FD8(param0->unk_04);

    if (v0 > 10) {
        v0 = 10;
    }

    v1 = param0->unk_8C;

    for (v2 = 0; v2 < v0; v2++) {
        ov102_021EC13C(param0, v2, v1);

        if (v2 & 1) {
            v1 += 24;
        }
    }

    CopyWindowPixelsToVram_TextMode(&param0->unk_10);
}
