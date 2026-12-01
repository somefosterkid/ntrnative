#include "global.h"
#include "error_handling.h"
#include "unk_02005D10.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F43EC(Ov96Hud *);
s32 ov96_021F46BC(Ov96HudSub *, u8 *);
s32 ov96_021F47F0(Ov96HudSub *arg0, s32 arg1);
s32 ov96_021F480C(Ov96HudSub *, BgConfig *);
s32 ov96_021F48A8(Ov96HudSub *, BgConfig *, s32);
s32 ov96_021F4A60(Ov96HudSub *, BgConfig *);
void ov96_021F45F4(Ov96Hud *arg0, s32 arg1, u8 *arg2);

void ov96_021F45F4(Ov96Hud *arg0, s32 arg1, u8 *arg2) {
    void (*temp_r1)(Ov96Hud *);
    u8 temp_r7;
    Ov96HudSub *temp_r4;

    temp_r4 = &arg0->sub;
    temp_r7 = ov96_021F46BC(temp_r4, arg2);
    if ((arg1 == 0) && (temp_r4->shown != 0)) {
        ov96_021F43EC(arg0);
    }
    if (temp_r4->active != 0) {
        if (arg1 != 0) {
            if (temp_r4->shown == 0) {
                temp_r4->shown = 1;
                if (ov96_021F47F0(temp_r4, 1) != 1) {
                    GF_AssertFail();
                }
                ov96_021F480C(temp_r4, arg0->bgConfig);
            }
        } else if ((temp_r7 != 0xC) && (ov96_021F47F0(temp_r4, 2) != 0)) {
            PlaySE(0x89EU);
            ov96_021F48A8(temp_r4, arg0->bgConfig, temp_r7);
        }
    } else {
        ov96_021F4A60(temp_r4, arg0->bgConfig);
    }
    temp_r1 = temp_r4->onUpdate;
    if (temp_r1 != NULL) {
        temp_r1(arg0);
        return;
    }
    GF_AssertFail();
}
