#include "global.h"

#include "message_format.h"
#include "msgdata.h"
#include "overlay_14_box_funcs.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "overlay_14_unk_struct_ov14_boxsys.h"

void ov14_021F6698(UnkStruct_ov14_boxapp *param_1, s32 param_2, s32 param_3);

void ov14_021F6768(UnkStruct_ov14_boxapp *param_1, u32 param_2, s32 param_3) {
    if (param_2 == 0) {
        BufferItemName(param_1->sys->unk_24, 0, 0x70);
        ov14_021F6698(param_1, 0x37, param_3);
        return;
    }
    BufferItemName(param_1->sys->unk_24, 0, param_2);
    ov14_021F6698(param_1, 0x10, param_3);
    return;
}
