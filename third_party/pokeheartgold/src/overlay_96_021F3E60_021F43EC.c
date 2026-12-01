#include "global.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F4724(Ov96HudSub *);
void ov96_021F43EC(Ov96Hud *hud);

void ov96_021F43EC(Ov96Hud *hud) {
    u8 v0;

    v0 = 0;
    do {
        hud->sub.seen[v0] = 0;
        v0 += 1;
    } while ((u32)v0 < 0xCU);
    hud->sub.shown = 0;
    ov96_021F4724(&hud->sub);
}
