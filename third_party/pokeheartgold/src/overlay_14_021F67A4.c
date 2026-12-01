#include "global.h"

#include "overlay_14_unk_struct_ov14_boxsys.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "overlay_14_box_funcs.h"

void ov14_021F6698(UnkStruct_ov14_boxapp *app, s32 msgId, s32 windowIdx);

void ov14_021F67A4(UnkStruct_ov14_boxapp *app, s32 windowIdx);

void ov14_021F67A4(UnkStruct_ov14_boxapp *app, s32 windowIdx) {
    ov14_021F6698(app, 0x23, windowIdx);
}
