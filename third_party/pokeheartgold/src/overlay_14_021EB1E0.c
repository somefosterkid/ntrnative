#include "global.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"

#include "touchscreen.h"
#include "unk_02005D10.h"

extern u8 gSystem;

u32 ov14_021EB1E0(UnkStruct_ov14_boxapp *param_1);

u32 ov14_021EB1E0(UnkStruct_ov14_boxapp *param_1) {
    BOOL BVar1;

    BVar1 = System_GetTouchNew();
    if (BVar1 == 1) {
        PlaySE(0x5dd);
        return param_1->unk30;
    }
    if ((((u32 *)&gSystem)[0x12] & 3) != 0) {
        PlaySE(0x5dd);
        return param_1->unk30;
    }
    return 6;
}
