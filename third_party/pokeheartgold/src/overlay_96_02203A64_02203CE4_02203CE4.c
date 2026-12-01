#include "global.h"

#include "bg_window.h"
#include "overlay_96_ov96_pic_panel.h"


void ov96_02203CE4(Ov96PicPanel *arg0);

void ov96_02203CE4(Ov96PicPanel *arg0) {
    s32 var_r4;
    u8 temp_r0;

    if (arg0->unk_6C[4] != 0) {
        arg0->unk_6C[5] = (u8)(arg0->unk_6C[5] + 1);
        temp_r0 = arg0->unk_6C[5];
        var_r4 = 0 - ((temp_r0 % 2) * 8);
        if ((u32)temp_r0 >= 0xAU) {
            var_r4 = 0;
            arg0->unk_6C[4] = 0U;
            arg0->unk_6C[5] = 0U;
        }
        ScheduleSetBgPosText(arg0->bgConfig, 4U, BG_POS_OP_SET_XSCALE, var_r4);
        ScheduleSetBgPosText(arg0->bgConfig, 5U, BG_POS_OP_SET_XSCALE, var_r4);
        ScheduleSetBgPosText(arg0->bgConfig, 6U, BG_POS_OP_SET_XSCALE, var_r4);
        return;
    }
    ScheduleSetBgPosText(arg0->bgConfig, 4U, BG_POS_OP_SET_XSCALE, 0);
    ScheduleSetBgPosText(arg0->bgConfig, 5U, BG_POS_OP_SET_XSCALE, 0);
    ScheduleSetBgPosText(arg0->bgConfig, 6U, BG_POS_OP_SET_XSCALE, 0);
}
