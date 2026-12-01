#include "global.h"

#include "bg_window.h"
#include "obj_char_transfer.h"
#include "unk_02013534.h"
#include "overlay_102_app_021e937c.h"

void ov102_021E937C(Ov102App_021E937C *arg0);

void ov102_021E937C(Ov102App_021E937C *arg0) {
    s32 var_r6;

    for (var_r6 = 0; var_r6 < 2; var_r6++) {
        TextOBJ_Destroy(arg0->unk_214[var_r6].unk_0);
        sub_02021B5C(&arg0->unk_214[var_r6].unk_4);
        arg0->unk_214[var_r6].unk_0 = NULL;
    }
    sub_02013938(arg0->unk_200);
    RemoveWindow(&arg0->unk_204);
    sub_020135AC(arg0->unk_1FC);
}
