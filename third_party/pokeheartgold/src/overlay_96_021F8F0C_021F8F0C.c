#include "global.h"

#include "bg_window.h"
#include "heap.h"
#include "unk_02013534.h"
#include "overlay_96_panel.h"

void ov96_021F91CC(Ov96PlateText *param_1);
void ov96_021F8F0C(Ov96Panel *panel);

void ov96_021F8F0C(Ov96Panel *panel) {
    s32 var_r4;
    Ov96TextWindow *temp_r4;

    var_r4 = 0;
    do {
        ov96_021F91CC(&panel->rows[var_r4].name);
        var_r4 += 1;
    } while (var_r4 < 4);
    temp_r4 = &panel->window;
    sub_02013938(temp_r4->textMgr);
    RemoveWindow(&temp_r4->window);
    sub_020135AC(panel->fontSystem);
    Heap_Free(panel);
}
