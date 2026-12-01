#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

#include "bg_window.h"




void ov102_021EBE3C(UnkStruct_ov20_021D4210 *param_1) {
    G2_SetBlendAlpha(4, 0x3f, 0, 0x10);
    ToggleBgLayer(2, 1);
    param_1->unk_80 = 0;
    ov102_021EC37C(&param_1->unk_40, 4, 0x3f, 0, 0x7c, 0xc);
    return;
}
