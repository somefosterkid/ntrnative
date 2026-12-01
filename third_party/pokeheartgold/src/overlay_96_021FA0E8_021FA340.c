#include "global.h"

#include "overlay_96_lane_fx.h"
#include "overlay_96_unk_struct_ov96_021_fab24.h"

Ov96Digit *ov96_021FBE44(Ov96Digit *param_1, s32 param_2);

Ov96Digit *ov96_021FA340(UnkStruct_ov96_021FAB24 *arg0, s32 param_2);

Ov96Digit *ov96_021FA340(UnkStruct_ov96_021FAB24 *arg0, s32 param_2) {
    return ov96_021FBE44(arg0->digits, param_2);
}
