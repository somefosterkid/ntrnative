#include "global.h"
#include "bg_window.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4724(Ov96HudSub *arg0);
void ov96_021F48FC(Ov96HudSub *, BgConfig *);
void ov96_021F4990(Ov96HudSub *param_1, BgConfig *param_2);
extern s32 ov96_0221DC04[];
void ov96_021F4A60(Ov96HudSub *param_1, BgConfig *param_2);
void ov96_021F4EF8(Ov96HudSub *, BgConfig *);
void ov96_021F4A9C(Ov96Hud *arg0);

void ov96_021F4A60(Ov96HudSub *param_1, BgConfig *param_2) {
    u16 remainder;

    ov96_021F4724(param_1);
    if (ov96_0221DC04[param_1->cycle] == 3) {
        ov96_021F48FC(param_1, param_2);
    } else {
        ov96_021F4990(param_1, param_2);
    }
    remainder = (s32)(param_1->cycle + 1) % (s32)(3);
    param_1->cycle = remainder;
}

void ov96_021F4A9C(Ov96Hud *arg0) {
    if (arg0->sub.shownProgress != arg0->sub.progress) {
        ov96_021F4EF8(&arg0->sub, arg0->bgConfig);
        BgTilemapRectChangePalette(arg0->bgConfig, 6U, 3U, 7U, 0xCU, 8U, 3U);
        ScheduleBgTilemapBufferTransfer(arg0->bgConfig, 6U);
    }
}
