#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_pic_panel.h"


void ov96_02203CA4(Ov96PicPanel *arg0, u32 arg1, s32 arg2);

void ov96_02203CA4(Ov96PicPanel *arg0, u32 arg1, s32 arg2) {
    if (arg1 >= 3U) {
        GF_AssertFail();
    }
    ov96_021EB570(arg0->picObjs[arg1], arg2 + arg1);
}


int ov96_02203CC4(Ov96PicPanel *param_1, s32 param_2);

int ov96_02203CC4(Ov96PicPanel *param_1, s32 param_2) {
    return ov96_021EB57C(param_1->picObjs[param_2]);
}

void ov96_02203CD4(Ov96PicPanel *param_1);

void ov96_02203CD4(Ov96PicPanel *param_1) {
    param_1->unk_6C[4] = 1;
    param_1->unk_6C[5] = 0;
    return;
}
