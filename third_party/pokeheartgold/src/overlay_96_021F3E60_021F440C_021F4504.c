#include "global.h"
#include "error_handling.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4504(Ov96HudSub *sub, u32 param_2, u32 param_3);

void ov96_021F4504(Ov96HudSub *sub, u32 param_2, u32 param_3) {
    if ((1 + 1) <= param_2) {
        GF_AssertFail();
    }
    if ((0xb + 1) <= param_3) {
        GF_AssertFail();
    }
    DC_FlushRange(sub->icons[param_3].charData, 0xc80);
    GXS_LoadOBJ(sub->icons[param_3].charData, sub->charLoc[param_2], 0xc80);
    DC_FlushRange(sub->icons[param_3].plttData, 0x20);
    GXS_LoadOBJPltt(sub->icons[param_3].plttData, sub->plttLoc[param_2], 0x20);
}
