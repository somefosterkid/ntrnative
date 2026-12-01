#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "heap.h"
#include "field/overlay_01_021FB878.h"

#include "overlay_96_sub_bg.h"

void ov96_021EE5E0(Ov96SubBg *param0) {
    s32 var_r4;
    Window *var_r5;

    var_r4 = 0;
    var_r5 = param0->windows;
    do {
        ClearWindowTilemapAndCopyToVram(var_r5);
        RemoveWindow(var_r5);
        var_r4 += 1;
        var_r5++;
    } while (var_r4 < 2);
    NARC_Delete(param0->narc);
    Heap_Free(param0);
}
