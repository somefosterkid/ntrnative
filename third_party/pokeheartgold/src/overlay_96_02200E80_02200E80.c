#include "global.h"

#include "overlay_96_ov96_rower_ai.h"

void ov96_02200E80(Ov96RowerAi *arg0, s32 *arg1);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_02200E80(Ov96RowerAi *arg0, s32 *arg1) {
    s32 i;
    Ov96AiObstacle *row;
    s32 *var_r1;
    u8 temp_r3;
    u16 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r7;
    u8 temp_r4;

    row = arg0->obst;
    var_r1 = arg1;
    i = 0;
    do {
        temp_r4 = (u8)*var_r1;
        row->kind = (s32)temp_r4;
        temp_r3 = (u8)(*var_r1 >> 8);
        temp_r3_2 = (u16)(*var_r1 >> 16);
        if (temp_r4 != 0) {
            row->active = 1;
            temp_r4_2 = row->kind;
            if (temp_r4_2 == 2) {
                row->size = 0x20;
            } else if (temp_r4_2 == 1) {
                row->size = 0x30;
            } else {
                row->size = 0x40;
            }
            temp_r7 = row->size;
            row->x = (s32)(temp_r3_2 - (temp_r7 / 2));
            temp_r4_3 = row->size;
            row->y = (s32)((temp_r3 + 0x20) - (temp_r4_3 / 2));
        } else {
            row->active = 0;
        }
        i += 1;
        var_r1 += 1;
        row += 1;
    } while (i < 0x1E);
}
#else
// DS form: the compiler hoists the +0x40 of the typed row walk, so the raw offsets are kept for the match.
void ov96_02200E80(Ov96RowerAi *arg0, s32 *arg1) {
    s32 var_r5;
    s32 *var_r1;
    u8 temp_r3;
    u16 temp_r3_2;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r7;
    u8 temp_r4;
    u8 *var_r0;

    var_r0 = (u8 *)arg0;
    var_r1 = arg1;
    var_r5 = 0;
    do {
        temp_r4 = (u8)*var_r1;
        *(s32 *)(var_r0 + 0x4C) = (s32)temp_r4;
        temp_r3 = (u8)(*var_r1 >> 8);
        temp_r3_2 = (u16)(*var_r1 >> 16);
        if (temp_r4 != 0) {
            *(s32 *)(var_r0 + 0x40) = 1;
            temp_r4_2 = *(s32 *)(var_r0 + 0x4C);
            if (temp_r4_2 == 2) {
                *(s32 *)(var_r0 + 0x50) = 0x20;
            } else if (temp_r4_2 == 1) {
                *(s32 *)(var_r0 + 0x50) = 0x30;
            } else {
                *(s32 *)(var_r0 + 0x50) = 0x40;
            }
            temp_r7 = *(s32 *)(var_r0 + 0x50);
            *(s32 *)(var_r0 + 0x44) = (s32)(temp_r3_2 - (temp_r7 / 2));
            temp_r4_3 = *(s32 *)(var_r0 + 0x50);
            *(s32 *)(var_r0 + 0x48) = (s32)((temp_r3 + 0x20) - (temp_r4_3 / 2));
        } else {
            *(s32 *)(var_r0 + 0x40) = 0;
        }
        var_r5 += 1;
        var_r1 += 1;
        var_r0 += 0x14;
    } while (var_r5 < 0x1E);
}
#endif
