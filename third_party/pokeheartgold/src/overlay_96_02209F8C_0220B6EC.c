#include "global.h"

#include "error_handling.h"
#include "sprite.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_0220C578(void *, s32);

void ov96_0220B6EC(UnkStruct_ov96_0220B9A8 *arg0);

void ov96_0220B6EC(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0->mode == 3) {
        GF_AssertFail();
    }
    ov96_0220C578(arg0, 3);
}

void ov96_0220B708(UnkStruct_ov96_0220B9A8 *param_1, s32 param_2);

void ov96_0220B708(UnkStruct_ov96_0220B9A8 *param_1, s32 param_2) {
    s32 iVar1;

    if (param_1 == NULL) {
        GF_AssertFail();
    }
    iVar1 = 0;
    do {
        if (param_1->sprites[iVar1] != NULL) {
            ManagedSprite_SetAnimateFlag(param_1->sprites[iVar1], param_2);
        }
        iVar1 = iVar1 + 1;
    } while (iVar1 < 9);
    return;
}

u32 ov96_0220B730(UnkStruct_ov96_0220B9A8 *arg0);

u32 ov96_0220B730(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return arg0->mode;
}

s32 ov96_0220B744(UnkStruct_ov96_0220B9A8 *arg0);

s32 ov96_0220B744(UnkStruct_ov96_0220B9A8 *arg0) {
    s32 v1;
    u32 v0;

    v1 = 1;
    v0 = arg0->mode;
    if ((v0 != 0) && (v0 != 1)) {
        v1 = 0;
    }
    return v1;
}

u32 *ov96_0220B758(UnkStruct_ov96_0220B9A8 *arg0);

u32 *ov96_0220B758(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return &arg0->slots[arg0->sel].raw;
}

u32 ov96_0220B774(UnkStruct_ov96_0220B9A8 *arg0);

u32 ov96_0220B774(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return arg0->flag;
}

u32 ov96_0220B788(UnkStruct_ov96_0220B9A8 *arg0);

u32 ov96_0220B788(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return arg0->flag2;
}
