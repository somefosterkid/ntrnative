#include "global.h"

#include "overlay_14_unk_struct_ov14_boxsys.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"

#include "message_format.h"
#include "msgdata.h"
#include "overlay_14_box_funcs.h"

void ov14_021F6698(UnkStruct_ov14_boxapp *param_1, s32 param_2, s32 param_3);
void ov14_021F68C0(UnkStruct_ov14_boxapp *param_1, u32 param_2, s32 param_3);

void ov14_021F68C0(UnkStruct_ov14_boxapp *param_1, u32 param_2, s32 param_3) {
    s32 unaff_r4;

    switch (param_2) {
    case 2:
        unaff_r4 = 0x1a;
        BufferItemName(param_1->sys->unk_24, 0, param_1->sys->unk_88C8);
        break;
    case 3:
        unaff_r4 = 0x1b;
        BufferItemName(param_1->sys->unk_24, 0, param_1->sys->unk_88C8);
        break;
    case 4:
        unaff_r4 = 0x18;
        break;
    case 5:
        unaff_r4 = 0x22;
        break;
    case 6:
        unaff_r4 = 0xe;
        break;
    case 7:
        unaff_r4 = 0x3b;
    }
    ov14_021F6698(param_1, unaff_r4, param_3);
    return;
}
