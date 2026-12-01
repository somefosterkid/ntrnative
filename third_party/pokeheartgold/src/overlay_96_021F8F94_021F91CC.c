#include "global.h"

#include "obj_char_transfer.h"
#include "unk_02013534.h"
#include "overlay_96_name_plate.h"

void ov96_021F91CC(Ov96PlateText *param_1);

void ov96_021F91CC(Ov96PlateText *param_1) {
    if (param_1->textObj != NULL) {
        TextOBJ_Destroy(param_1->textObj);
        sub_02021B5C(&param_1->res);
        param_1->textObj = NULL;
    }
    return;
}
