#include "global.h"

#include "system.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "unk_020932E0.h"
#include "unk_020957B0.h"

s32 sub_02093630(UnkStruct_020932E0 *arg0) {
    s32 ret = 0;
    s32 v1 = 0;
    u8 area;
    s32 idx;
    s8 dx;
    s8 dy;
    VecFx32 pos;

    if (!System_GetTouchHeld() && arg0->unk_46C0 == 0 && (v1 = gSystem.newKeys) != 0) {
        dx = 0;
        dy = 0;
        area = sub_02095DD8(arg0->unk_46B8);
        switch (v1) {
        case 0x20:
            if (area == 5) {
                sub_02095540(arg0);
            } else {
                dx--;
            }
            break;
        case 0x10:
            if (area == 5) {
                sub_020955EC(arg0);
            } else {
                dx++;
            }
            break;
        case 0x40:
            dy--;
            break;
        case 0x80:
            dy++;
            break;
        case 1:
            ret = sub_02095354(arg0);
            if (ret != 0 && ret != 3) {
                PlaySE(0x5DD);
            }
            break;
        case 2:
            ret = sub_020954CC(arg0);
            if (ret != 0 && ret != 3) {
                PlaySE(0x5DD);
            }
            break;
        }
        if (dx != 0 || dy != 0) {
            s32 r = sub_02095D88(arg0->unk_46B8, dx, dy);
            sub_02095238(arg0);
            if (r != 0) {
                PlaySE(0x5DC);
            }
        }
    }
    if (v1 == 0 && arg0->unk_46BC == 0) {
        if (System_GetTouchNew() && arg0->unk_4680 == 0) {
            arg0->unk_46C4 = 1;
            idx = TouchscreenHitbox_FindRectAtTouchNew(arg0->unk_7E4);
            if (idx != -1) {
                if (idx < 30) {
                    if (arg0->unk_F != 0x12 || idx < 6) {
                        sub_02095D40(arg0->unk_46B8, 2, idx & 0xff);
                        if (sub_02094794(arg0, idx) == 1) {
                            PlaySE(0x5EB);
                            sub_020948C4(arg0, 1, idx);
                            ret = 1;
                        }
                    }
                } else if (idx >= 33 && idx < arg0->unk_D + 33) {
                    sub_02095D40(arg0->unk_46B8, 3, (idx - 33) & 0xff);
                    if (sub_02094860(arg0, idx - 33) == 1) {
                        PlaySE(0x5EB);
                        sub_020948C4(arg0, 2, idx - 33);
                        ret = 1;
                    }
                } else {
                    switch (idx) {
                    case 31:
                        sub_02095540(arg0);
                        break;
                    case 32:
                        sub_020955EC(arg0);
                        break;
                    case 30:
                        if (arg0->unk_13 != 0) {
                            pos.x = 14 << 16;
                            pos.y = 11 << 16;
                            pos.z = 0;
                            Sprite_SetMatrix(arg0->unk_8C0, &pos);
                            sub_02095D40(arg0->unk_46B8, 1, 0);
                            sub_0209569C(arg0);
                            ret = 3;
                        }
                        break;
                    }
                }
                sub_020956B8(arg0);
            }
            arg0->unk_46C0 = 1;
        } else if (System_GetTouchHeld() && arg0->unk_46C4 != 0) {
            sub_020949F4(arg0);
            arg0->unk_46C0 = 1;
        } else {
            sub_02094A70(arg0);
            arg0->unk_46C0 = 0;
            arg0->unk_46C4 = 0;
        }
    }
    if (arg0->unk_E == arg0->unk_D) {
        arg0->unk_14 = 1;
    }
    return ret;
}
