#include "global.h"
#include "pokeathlon/pokeathlon.h"
#include "error_handling.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4688(Ov96Hud *arg0, u32 arg1, s32 arg2);

void ov96_021F4688(Ov96Hud *arg0, u32 arg1, s32 arg2) {
    u8 v0;

    if (arg2 == ov96_021E5F24(arg0->data)) {
        v0 = arg0->sub.progress;
        if (v0 != arg1) {
            if ((u32)v0 >= arg1) {
                GF_AssertFail();
            }
            arg0->sub.progress = (u8)arg1;
        }
    }
}

u8 ov96_021F46B4(Ov96Hud *arg0);

u8 ov96_021F46B4(Ov96Hud *arg0) {
    return arg0->sub.progress;
}
