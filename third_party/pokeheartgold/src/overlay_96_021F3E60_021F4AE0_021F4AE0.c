#include "global.h"
#include "gf_gfx_planes.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F4724(Ov96HudSub *);
s32 ov96_021F4E9C(u8, s32 *, struct Ov96Obj *);
extern s32 ov96_0221C01C;
void ov96_021F4AE0(Ov96Hud *arg0);

void ov96_021F4AE0(Ov96Hud *arg0) {
    u16 temp_r0;
    Ov96HudSub *temp_r4;

    temp_r4 = &arg0->sub;
    temp_r4->timer = (u16)(temp_r4->timer + 1);
    temp_r0 = temp_r4->timer;
    if ((u32)temp_r0 > 0x46U) {
        ov96_021F4724(temp_r4);
        return;
    }
    ov96_021F4E9C((u8)temp_r0, &ov96_0221C01C, temp_r4->objs[0]);
    temp_r4->scroll = (u8)(temp_r4->scroll + 0x20);
    reg_G2S_DB_BG2OFS = (temp_r4->scroll << 0x10) & 0x01FF0000;
}

s32 ov96_021F4DAC(u32, s32 *, struct Ov96Obj *);
extern s32 ov96_0221C050;
extern s32 ov96_0221C080;
void ov96_021F4B34(Ov96Hud *arg0);

void ov96_021F4B34(Ov96Hud *arg0) {
    s32 temp_r0_2;
    s32 temp_r1;
    u16 temp_r0;
    u32 temp_r5;
    Ov96HudSub *temp_r4;

    temp_r4 = &arg0->sub;
    temp_r4->timer = (u16)(temp_r4->timer + 1);
    temp_r0 = temp_r4->timer;
    if ((u32)temp_r0 > 0x32U) {
        ov96_021F4724(temp_r4);
        return;
    }
    if (temp_r0 == 5) {
        GfGfx_EngineBTogglePlanes(8U, 1U);
    } else if ((u32)temp_r0 > 0xFU) {
        temp_r0_2 = temp_r0 - 0xF;
        if (temp_r0_2 <= 4) {
            temp_r1 = temp_r0_2 * 0x10;
            temp_r5 = (u32)((temp_r1 + ((u32)(temp_r1 >> 1) >> 0x1E)) << 0xE) >> 0x10;
            G2S_SetBlendAlpha(8, 0x34, 0x10 - temp_r5, (s32)temp_r5);
        }
    }
    ov96_021F4DAC((u8)temp_r4->timer, &ov96_0221C050, temp_r4->objs[0]);
    ov96_021F4DAC((u8)temp_r4->timer, &ov96_0221C080, temp_r4->objs[1]);
}
