#include "global.h"

#include "bg_window.h"

#include "overlay_96_app_02210C98.h"

s32 ov96_02214044(Ov96App_02210C98 *, u8, s32);

extern u8 ov96_0221D1F4[4];

void ov96_02214278(SysTask *task, void *param);

void ov96_02214278(SysTask *task, void *param) {
    Ov96App_02210C98_Task *arg1 = param;
    u8 spC[4];
    s32 temp;
    u8 var;

    switch (arg1->unk_0) {
    case 0:
        break;
    case 1:
        if (arg1->unk_E != 0) {
            if (arg1->unk_F != 0) {
                ov96_02214044(arg1->unk_8, arg1->unk_1, 1);
            } else {
                ov96_02214044(arg1->unk_8, arg1->unk_1, 2);
            }
        } else {
            ov96_02214044(arg1->unk_8, arg1->unk_1, 3);
        }
        arg1->unk_2 = 0;
        arg1->unk_C[1] = 0;
        arg1->unk_C[0] = 0;
        arg1->unk_0 = 2;
        break;
    case 2:
        arg1->unk_2 += 1;
        if (arg1->unk_2 > 0x1EU) {
            BgTilemapRectChangePalette(arg1->unk_8->unk_4, 1U, (u8)(arg1->unk_1 * 8), 0U, 8U, 2U, 1U);
            ScheduleBgTilemapBufferTransfer(arg1->unk_8->unk_4, 1U);
            ov96_02214044(arg1->unk_8, arg1->unk_1, 0);
            arg1->unk_3 = -1;
            arg1->unk_0 = 0;
            break;
        }
        if (arg1->unk_C[0] == 0) {
            u8 *hi = &spC[2];
            u8 *lo;
            spC[2] = ov96_0221D1F4[2];
            spC[3] = ov96_0221D1F4[3];
            lo = &spC[0];
            spC[0] = ov96_0221D1F4[0];
            spC[1] = ov96_0221D1F4[1];
            temp = arg1->unk_C[1] + 1;
            arg1->unk_C[1] = temp % 2;
            arg1->unk_C[0] = 5;
            if (arg1->unk_E != 0) {
                var = hi[arg1->unk_C[1]];
            } else {
                var = lo[arg1->unk_C[1]];
            }
            BgTilemapRectChangePalette(arg1->unk_8->unk_4, 1U, (u8)(arg1->unk_1 * 8), 0U, 8U, 2U, var);
            ScheduleBgTilemapBufferTransfer(arg1->unk_8->unk_4, 1U);
        } else {
            arg1->unk_C[0] -= 1;
        }
        break;
    }
}
