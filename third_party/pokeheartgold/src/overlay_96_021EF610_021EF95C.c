#include "global.h"
struct UnkStruct_ov96_021EF610;

#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_021_ef610.h"

extern s16 ov96_0221BA80;

void ov96_021EF95C(UnkStruct_ov96_021EF610 *arg0, s32 arg1);

void ov96_021EF95C(UnkStruct_ov96_021EF610 *arg0, s32 arg1) {
    s32 v2;
    s16 *v0;
    v2 = 0;
    v0 = &ov96_0221BA80;
    v0 = v0 + (arg1 * 8);
    do {
        ManagedSprite_SetPositionXYWithSubscreenOffset(arg0->sprites[v2], v0[0], v0[1], 0x200000);
        v0 += 2;
        v2 += 1;
    } while (v2 < 4);
}

void ov96_021EFA04(UnkStruct_ov96_021EF610 *param_1);

void ov96_021EF98C(struct UnkStruct_ov96_021EF610 *param_1);

void ov96_021EF98C(UnkStruct_ov96_021EF610 *param_1) {
    param_1->unk_21 = 0;
    ov96_021EFA04(param_1);
    return;
}
