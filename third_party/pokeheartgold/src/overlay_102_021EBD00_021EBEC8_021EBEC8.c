#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

#include "bg_window.h"




u32 ov102_021EBEC8(UnkStruct_ov20_021D4210 *param_1) {
    s32 iVar1;
    if (param_1->unk_80 == 0) {
        iVar1 = ov102_021EC3AC(&param_1->unk_40);
        if (iVar1 != 0) {
            ToggleBgLayer(2, 0);
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
