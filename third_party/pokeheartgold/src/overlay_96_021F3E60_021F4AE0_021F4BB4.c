#include "global.h"
#include "bg_window.h"
#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4724(Ov96HudSub *arg0);
void ov96_021F4BB4(Ov96Hud *arg0);

void ov96_021F4BB4(Ov96Hud *arg0) {
    MtxFx22 mtx;
    VecFx32 pos;
    Ov96HudSub *temp_r4;
    u16 temp_r4_2;
    s32 temp_r1;
    u16 temp_r0;
    u16 temp_r0_2;
    s32 temp_r0_3;

    temp_r4 = &arg0->sub;
    temp_r4->timer = (u16)(temp_r4->timer + 1);
    temp_r0 = temp_r4->timer;
    if ((u32)temp_r0 > 0x50U) {
        ov96_021F4724(temp_r4);
        return;
    }
    if (temp_r0 == 0x29) {
        ov96_021EB52C(temp_r4->unk_C4, 1, 1);
    } else if (temp_r0 == 0x3D) {
        ov96_021EB52C(temp_r4->unk_C4, 1, 0);
    }
    temp_r0_2 = temp_r4->timer;
    if ((u32)temp_r0_2 <= 0x28U) {
        temp_r0_3 = (s32)(4096.0f * ((f32)temp_r0_2 / 40.0f));
        mtx._00 = temp_r0_3;
        mtx._01 = 0;
        mtx._10 = 0;
        mtx._11 = temp_r0_3;
        OS_WaitVBlankIntr();
        SetBgAffine(arg0->bgConfig, 7U, &mtx, 0x80, 0x60);
        return;
    }
    if (((u32)temp_r0_2 > 0x28U) && ((u32)temp_r0_2 <= 0x3CU)) {
        pos.z = 0;
        temp_r1 = 0x90 * (temp_r0_2 - 0x28);
        pos.x = ((temp_r1 / 20) + 0x38) << 0xC;
        pos.y = 0x290000;
        Sprite_SetMatrix(ov96_021EB5B8(temp_r4->unk_C4), &pos);
        return;
    }
    ov96_021EB52C(temp_r4->unk_C4, 1, 0);
    temp_r4_2 = (u16)((s32)((temp_r4->timer - 0x3C) * 0x10) / 20);
    G2S_SetBlendAlpha(8, 0x24, 0x10 - temp_r4_2, (s32)temp_r4_2);
}
