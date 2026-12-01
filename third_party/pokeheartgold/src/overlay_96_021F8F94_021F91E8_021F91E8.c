#include "global.h"

#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_panel.h"

void ov96_021F91E8(Ov96PanelRow *row, s32 arg1);

void ov96_021F91E8(Ov96PanelRow *row, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;

    temp_r0 = arg1 / 100;
    temp_r6 = arg1 - (0x64 * temp_r0);
    temp_r0_2 = temp_r6 / 10;
    Sprite_SetAnimCtrlSeq(ov96_021EB5B8(row->objs[1]), temp_r0 + 1);
    Sprite_SetAnimCtrlSeq(ov96_021EB5B8(row->objs[2]), temp_r0_2 + 1);
    Sprite_SetAnimCtrlSeq(ov96_021EB5B8(row->objs[3]), (temp_r6 - (0xA * temp_r0_2)) + 1);
}
