#include "global.h"

#include "error_handling.h"
#include "overlay_96_lane_fx.h"

Ov96Digit *ov96_021FBE44(Ov96Digit *param_1, s32 param_2);

extern const VecFx32 ov96_0221C5B8;

void ov96_021FBE54(Ov96Digit *param_1, s32 param_2);

u32 ov96_021FBE9C(Ov96Digit *param_1);

void ov96_021FBEDC(Ov96Digit *param_1, VecFx32 *param_2);

Ov96Digit *ov96_021FBF90(Ov96LaneFx *param_1, s32 param_2, s32 param_3);

Ov96Digit *ov96_021FBF90(Ov96LaneFx *param_1, s32 param_2, s32 param_3) {
    Ov96Digit *puVar1;
    s32 iVar2;
    VecFx32 VStack_24;

    puVar1 = ov96_021FBE44(param_1->sets[param_2].digits, param_1->sets[param_2].head & 0xff);
    iVar2 = ov96_021FBE9C(puVar1);
    if (iVar2 != 0) {
        GF_AssertFail();
        return NULL;
    }
    param_1->sets[param_2].head = (param_1->sets[param_2].head + 1) % 4;
    VStack_24 = ov96_0221C5B8;
    VStack_24.y += param_3 * 0x1000;
    switch (param_2) {
    case 0:
        VStack_24.x = 0x30000;
        break;
    case 1:
        VStack_24.x = 0x80000;
        break;
    case 2:
        VStack_24.x = 0xd0000;
        break;
    }
    ov96_021FBEDC(puVar1, &VStack_24);
    ov96_021FBE54(puVar1, 1);
    return puVar1;
}
