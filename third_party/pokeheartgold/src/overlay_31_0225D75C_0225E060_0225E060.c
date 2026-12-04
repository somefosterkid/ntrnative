#include "global.h"

#include "bg_window.h"
#include "overlay_31.h"

extern const MartSubScreenTilemapCmd ov31_0225EF48[];

void ov31_0225E060(BgConfig *arg0, s32 arg1, s32 arg2);

void ov31_0225E060(BgConfig *arg0, s32 arg1, s32 arg2) {
    void *sp14;
    s32 sp10;
    s32 var_r7;
    u8 temp_r0;
    u8 temp_r4;
    const MartSubScreenTilemapCmd *var_r5;

    sp10 = arg1;
    sp14 = GetBgTilemapBuffer(arg0, (u8)arg1);
    if (arg2 != 6) {
        var_r5 = &ov31_0225EF48[arg2 * 4];
        var_r7 = 0;
        temp_r4 = (u8)sp10;
        do {
            temp_r0 = var_r5->kind;
            if (temp_r0 == 1) {
                LoadRectToBgTilemapRect(arg0, temp_r4, sp14 + ((var_r5->srcX + (var_r5->srcY << 5)) * 2), var_r5->x, var_r5->y, var_r5->w, var_r5->h);
            } else if (temp_r0 == 2) {
                FillBgTilemapRect(arg0, temp_r4, 0U, var_r5->x, var_r5->y, var_r5->w, var_r5->h, 0U);
            }
            var_r7 += 1;
            var_r5++;
        } while (var_r7 < 4);
    }
}
