#include "global.h"

#include "error_handling.h"
#include "overlay_96_panel.h"

void ov96_021F91E8(Ov96PanelRow *row, s32 arg1);
void ov96_021F910C(Ov96Panel *panel, s32 arg1, u32 arg2);

void ov96_021F910C(Ov96Panel *panel, s32 arg1, u32 arg2) {
    if (arg2 >= 4U) {
        GF_AssertFail();
    }
    panel->rows[arg2].value = arg1;
    ov96_021F91E8(&panel->rows[arg2], arg1);
}
