#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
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



void ov102_021EC090(UnkStruct_ov20_021D4210 *param0, int param1) {
    int v0, v1;

    if (param1 > 0) {
        v0 = (param0->unk_8C + 120) & 0xff;
        v1 = (v0 + (param1 * 24)) & 0xff;
    } else {
        v1 = param0->unk_8C;
        v0 = (v1 + (param1 * 24)) & 0xff;
    }

    if (v0 < v1) {
        FillWindowPixelRect(&param0->unk_10, 0, 0, v0, 26 * 8, (v1 - v0));
    } else {
        FillWindowPixelRect(&param0->unk_10, 0, 0, v0, 26 * 8, 256 - v0);
        FillWindowPixelRect(&param0->unk_10, 0, 0, 0, 26 * 8, v1);
    }
}

void ov102_021EC11C(struct UnkStruct_ov20_021D4210_t *arg0) {
    *((s32 *)&arg0->unk_8C) = 0x30;
    *((s32 *)&arg0->unk_90) = 0;
    BgSetPosTextAndCommit(arg0->unk_0C, 2U, BG_POS_OP_SET_XSCALE, 0);
}
