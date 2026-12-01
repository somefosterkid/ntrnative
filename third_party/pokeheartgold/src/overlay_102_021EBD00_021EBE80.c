#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"





s32 ov102_021EBE80(UnkStruct_ov20_021D4210 *arg0) {
    if (arg0->unk_80 == 0) {
        if (ov102_021EC3AC(&arg0->unk_40) != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}



void ov102_021EBEA4(UnkStruct_ov20_021D4210 *arg0) {
    arg0->unk_80 = 0;
    ov102_021EC37C(&arg0->unk_40, 4, 0x3F, 0x7C, 0, 0xC);
}
