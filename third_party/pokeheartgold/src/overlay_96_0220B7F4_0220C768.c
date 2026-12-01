#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "unk_02005D10.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_0220C768(ManagedSprite *arg0, s32 arg1, s32 arg2);

s32 ov96_0220C768(ManagedSprite *managedSprite, s32 numer, s32 denom) {
    f32 v2;
    s32 v0;
    s32 v1;

    v0 = (s32)(FX_Div(numer, denom) * 0x64) >> 0xC;
    if (v0 <= 0x28) {
        v1 = (0x64 - v0) * 2;
        if (v1 > 0) {
            v2 = 0.5f + (f32)(v1 << 0xC);
        } else {
            v2 = (f32)(v1 << 0xC) - 0.5f;
        }
        ManagedSprite_SetAnimSpeed(managedSprite, (s32)v2 / 100);
        return 1;
    }
    return 0;
}

void ov96_0220C7C4(UnkStruct_ov96_0220B9A8 *param_1);
void ov96_0220C7C4(UnkStruct_ov96_0220B9A8 *param_1) {
    param_1->flag = 1;
    param_1->timer = 0;
    ManagedSprite_SetAnim(param_1->sprites[1], 0x10);
    ManagedSprite_SetAnimSpeed(param_1->sprites[1], 0x1000);
    PlaySE(0x8bf);
    return;
}

void ov96_0220C7FC(UnkStruct_ov96_0220B9A8 *arg0);
void ov96_0220C7FC(UnkStruct_ov96_0220B9A8 *arg0) {
    arg0->flag = 0;
    arg0->timer = 0;
    arg0->val = 0;
    arg0->slots[arg0->sel].f.val = 10;
    ManagedSprite_SetDrawFlag(arg0->sprites[1], 0);
}
