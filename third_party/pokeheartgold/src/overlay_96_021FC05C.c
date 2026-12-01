#include "global.h"

#include "heap.h"
#include "error_handling.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_lane_fx.h"

void ov96_021FBE3C(void *);

void ov96_021FC05C(Ov96LaneFx *arg0);

Ov96Digit *ov96_021FBE44(Ov96Digit *, s32);
void ov96_021FBE4C(Ov96Digit *, struct Ov96Obj *, struct Ov96Obj *);
void ov96_021FC07C(Ov96LaneFx *param_1, Ov96SpriteMgr *param_2);

Ov96Digit *ov96_021FC0D0(Ov96LaneFx *arg0, u32 arg1);
u8 *ov96_021FC0E4(Ov96LaneFx *param_1);
u8 *ov96_021FC0E8(Ov96LaneFx *param_1);
u32 ov96_021FC0F4(Ov96LaneFx *);

void ov96_021FC05C(Ov96LaneFx *ptr) {
    s32 v0;
    Ov96DigitSet *v1;

    v0 = 0;
    v1 = ptr->sets;
    do {
        ov96_021FBE3C(v1->digits);
        v0 += 1;
        v1++;
    } while (v0 < 3);
    Heap_Free(ptr);
}

void ov96_021FC07C(Ov96LaneFx *param_1, Ov96SpriteMgr *param_2) {
    Ov96Digit *digit;
    struct Ov96Obj *obj0;
    struct Ov96Obj *obj1;
    s32 iVar4;
    Ov96DigitSet *set;
    s32 lane;

    lane = 0;
    set = param_1->sets;
    do {
        iVar4 = 0;
        do {
            digit = ov96_021FBE44(set->digits, iVar4);
            obj0 = ov96_021EB4F4(param_2, 0x65, 2);
            obj1 = ov96_021EB4F4(param_2, 0x67, 6);
            ov96_021FBE4C(digit, obj0, obj1);
            iVar4 = iVar4 + 1;
        } while (iVar4 < 4);
        set = set + 1;
        lane = lane + 1;
    } while (lane < 3);
    return;
}

Ov96Digit *ov96_021FC0D0(Ov96LaneFx *arg0, u32 arg1) {
    if (arg1 >= 3U) {
        GF_AssertFail();
    }
    return arg0->sets[arg1].digits;
}

u8 *ov96_021FC0E4(Ov96LaneFx *param_1) {
    return param_1->data;
}

u8 *ov96_021FC0E8(Ov96LaneFx *param_1) {
    return param_1->flags[0];
}

u32 ov96_021FC0F4(Ov96LaneFx *param_1) {
    return sizeof(param_1->flags);
}
