#include "global.h"
#include "overlay_41.h"
#include "overlay_41_unk_struct_ov22_02259d2c.h"
#include "g2d_renderer.h"
#include "filesystem.h"
#include "options.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_41_unk_struct_ov22_02259560.h"
#include "pokemon_types_def.h"
#include "overlay_74_main_menu_util.h"
#include "sys_task.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "bg_window.h"
#include "overlay_41_unk_struct_ov22_02257964.h"
#include "overlay_41_unk_struct_ov22_02257_f50.h"
#include "overlay_41_unk_struct_ov22_0225ab54.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_unk_struct_ov22_0225a154.h"
#include "pokepic.h"
#include "filesystem_files_def.h"
#include "overlay_41_unk_struct_ov22_02254de0.h"
#include "overlay_41_unk_struct_ov22_02259484.h"
#include "overlay_41_unk_struct_ov22_0225af68.h"
#include "overlay_41_unk_struct_ov22_0225899C.h"
#include "overlay_41_unk_struct_ov22_02258A48.h"
#include "overlay_41_unk_struct_ov22_0225A428.h"
#include "touchscreen.h"
#include "constants/heap.h"
#include "overlay_41_unk_struct_ov22_022597BC.h"
#include "overlay_41_unk_struct_ov22_0225_a0_e4.h"

void ov41_0224A27C(UnkStruct_ov22_02259D2C *work, void *arg1, enum MenuInputState *arg2);
void ov41_02247598(UnkStruct_ov22_02259C58 *button, void *data);
void ov41_022475B4(UnkStruct_ov22_02259C58 *button, void *data);
void ov41_022475D4(UnkStruct_ov22_02259C58 *button, void *data);
void ov41_022475F4(UnkStruct_ov22_02259C58 *button, void *data);
void ov41_02247628(UnkStruct_ov22_02259C58 *button, void *data);

void ov41_022474D4(UnkStruct_ov22_0225A0E4 *arg0);
void ov41_0224A3E4(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);
void ov41_0224A54C(UnkStruct_ov22_02259D2C *param0);
void ov41_0224A580(UnkStruct_ov22_02259D2C *param0);
void ov41_02247568(UnkStruct_ov22_0225A0E4 *param0);
void ov41_02247578(UnkStruct_ov22_0225A0E4 *param0);
void ov41_02247588(UnkStruct_ov22_0225A0E4 *param0);

void ov41_022474D4(UnkStruct_ov22_0225A0E4 *arg0) {
    ov41_0224A27C(&arg0->unk_4E0, arg0, &arg0->unk_6EC);
    ov41_0224A5D4(&arg0->unk_4E0, 0, ov41_022475B4, arg0, 0);
    ov41_0224A5D4(&arg0->unk_4E0, 1, ov41_022475D4, arg0, 0);
    ov41_0224A5D4(&arg0->unk_4E0, 2, ov41_022475F4, arg0, 0);
    ov41_0224A5D4(&arg0->unk_4E0, 3, ov41_02247628, arg0, 0);
    ov41_0224A5D4(&arg0->unk_4E0, 4, ov41_02247598, arg0, 0);
}

void ov41_02247568(UnkStruct_ov22_0225A0E4 *param0) {
    ov41_0224A3E4(&param0->unk_4E0, param0);
}

void ov41_02247578(UnkStruct_ov22_0225A0E4 *param0) {
    ov41_0224A54C(&param0->unk_4E0);
}

void ov41_02247588(UnkStruct_ov22_0225A0E4 *param0) {
    ov41_0224A580(&param0->unk_4E0);
}
