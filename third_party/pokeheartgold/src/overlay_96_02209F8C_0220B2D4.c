#include "global.h"

#include "sprite.h"
#include "sprite_system.h"

#include "overlay_96_app_0220a87c.h"

static s32 ov96_0220B2D4(Ov96App_0220A87C_Slot *arg0);

static s32 ov96_0220B2D4(Ov96App_0220A87C_Slot *arg0) {
    s16 v0;

    arg0->x = (s16)(arg0->x + (arg0->velX >> 0xC));
    arg0->velX = (s32)((s32)(arg0->velX * 4) / 3);
    arg0->y = (s16)(arg0->y - (arg0->velY >> 0xC));
    arg0->velY = (s32)(arg0->velY - 4);
    ManagedSprite_SetPositionXY(arg0->sprite, arg0->x, arg0->y);
    v0 = arg0->x;
    if (((s32)v0 < 0) || ((s32)v0 > 0x100)) {
        return 1;
    }
    return 0;
}

void ov96_0220B324(Ov96App_0220A87C_Slot *param_1);

void ov96_0220B324(Ov96App_0220A87C_Slot *param_1) {
    s32 iVar1;
    s32 iVar2;

    iVar2 = 0;
    do {
        if ((param_1->active == 1) && (iVar1 = ov96_0220B2D4(param_1), iVar1 != 0)) {
            ManagedSprite_SetDrawFlag(param_1->sprite, 0);
            param_1->active = 0;
        }
        iVar2 = iVar2 + 1;
        param_1 = param_1 + 1;
    } while (iVar2 < 0x10);
    return;
}

void ov96_0220B354(Ov96App_0220A87C_Slot *param_1);

void ov96_0220B354(Ov96App_0220A87C_Slot *param_1) {
    s32 iVar1;

    iVar1 = 0;
    do {
        if (param_1->active == 1) {
            ManagedSprite_SetAnimateFlag(param_1->sprite, 0);
        }
        iVar1 = iVar1 + 1;
        param_1 = param_1 + 1;
    } while (iVar1 < 0x10);
    return;
}
