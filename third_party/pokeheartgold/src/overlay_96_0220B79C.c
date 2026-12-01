#include "global.h"

#include "error_handling.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

u32 ov96_0220B79C(UnkStruct_ov96_0220B9A8 *param_1);
u8 ov96_0220B7B4(UnkStruct_ov96_0220B9A8 *arg0);
s32 ov96_0220B7CC(UnkStruct_ov96_0220B9A8 *arg0);

u32 ov96_0220B79C(UnkStruct_ov96_0220B9A8 *param_1) {
    if (param_1 == NULL) {
        GF_AssertFail();
    }
    return (u16)param_1->val;
}

u8 ov96_0220B7B4(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    return arg0->sel;
}

s32 ov96_0220B7CC(UnkStruct_ov96_0220B9A8 *arg0) {
    s32 v1;
    u32 v0;

    if (arg0 == NULL) {
        GF_AssertFail();
    }
    v1 = 1;
    v0 = arg0->mode;
    if ((v0 != 0) && ((v0 != 1) || (arg0->phase < 2U))) {
        v1 = 0;
    }
    return v1;
}
