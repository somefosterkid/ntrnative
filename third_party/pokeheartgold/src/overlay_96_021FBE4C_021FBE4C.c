#include "global.h"

#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_lane_fx.h"

void ov96_021FBE4C(Ov96Digit *digit, struct Ov96Obj *obj0, struct Ov96Obj *obj1);

void ov96_021FBE4C(Ov96Digit *digit, struct Ov96Obj *obj0, struct Ov96Obj *obj1) {
    digit->obj0 = obj0;
    digit->obj1 = obj1;
    return;
}

void ov96_021FBE54(Ov96Digit *digit, s32 param_2);

void ov96_021FBE54(Ov96Digit *digit, s32 param_2) {
    Sprite *sprite;

    if (param_2 != 0) {
        digit->active = 1;
        digit->flag = 1;
        ov96_021EB52C(digit->obj0, 1, 1);
        ov96_021EB52C(digit->obj1, 1, 0);
        sprite = ov96_021EB5B8(digit->obj1);
        Sprite_SetAnimActiveFlag(sprite, 0);
        return;
    }
    digit->active = 0;
    digit->flag = 0;
    ov96_021EB52C(digit->obj0, 0, 0);
    ov96_021EB52C(digit->obj1, 0, 0);
    return;
}

u32 ov96_021FBE9C(Ov96Digit *digit);

u32 ov96_021FBE9C(Ov96Digit *digit) {
    return digit->active;
}

u32 ov96_021FBEA0(Ov96Digit *digit);

u32 ov96_021FBEA0(Ov96Digit *digit) {
    return digit->flag;
}

void ov96_021FBEA4(Ov96Digit *digit);

void ov96_021FBEA4(Ov96Digit *digit) {
    Sprite *sprite;

    digit->flag = 0;
    sprite = ov96_021EB5B8(digit->obj1);
    ov96_021EB52C(digit->obj0, 1, 0);
    ov96_021EB52C(digit->obj1, 1, 1);
    Sprite_SetAnimActiveFlag(sprite, 1);
    Sprite_SetAnimCtrlSeq(sprite, 1);
    return;
}

void ov96_021FBEDC(Ov96Digit *digit, VecFx32 *param_2);

void ov96_021FBEDC(Ov96Digit *digit, VecFx32 *param_2) {
    Sprite *pSVar1;

    pSVar1 = ov96_021EB5B8(digit->obj0);
    Sprite_SetMatrix(pSVar1, param_2);
    pSVar1 = ov96_021EB5B8(digit->obj1);
    Sprite_SetMatrix(pSVar1, param_2);
    return;
}
