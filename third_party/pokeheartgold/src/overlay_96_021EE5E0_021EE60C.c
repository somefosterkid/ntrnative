#include "global.h"

#include "bg_window.h"

#include "overlay_96_sub_bg.h"

extern WindowTemplate ov96_0221B19A[2];

void ov96_021EE60C(Ov96SubBg *arg0, BgConfig *arg1) {
    WindowTemplate *var_r4;
    s32 var_r6;
    Window *var_r5;
    Ov96SubBg *var_r7;

    var_r7 = arg0;
    var_r4 = ov96_0221B19A;
    var_r7->bgConfig = arg1;
    var_r6 = 0;
    var_r5 = var_r7->windows;
    do {
        AddWindow(var_r7->bgConfig, var_r5, var_r4);
        FillWindowPixelBuffer(var_r5, 0U);
        ClearWindowTilemap(var_r5);
        var_r6 += 1;
        var_r4++;
        var_r5++;
    } while (var_r6 < 2);
}
