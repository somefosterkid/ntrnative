#include "global.h"

#include "assert.h"
#include "sprite.h"
#include "unk_02005D10.h"
#include "unk_020932E0.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// DS: sub_02093CE4 stays asm (asm/unk_020932E0_02093B84.s); the typed PC form lives here
s32 sub_02093CE4(UnkStruct_020932E0 *arg0) {
    s32 i;
    u8 n;
    UnkStruct_020932E0_Rect8 *rects;

    if (arg0->unk_469C == 1) {
        n = arg0->unk_D;
        rects = arg0->unk_46A4;
        for (i = 0; i < n; i++) {
            UnkStruct_020932E0_Rect8 *r = &rects[i];
            if (r->unk_4 == 0) {
                u32 x = arg0->unk_4698;
                u8 x0 = r->unk_0;
                u8 x1 = r->unk_2;
                u8 y0 = r->unk_1;
                if (arg0->unk_4694 - y0 < (u32)(r->unk_3 - y0) && x - x0 < x1 - x0) {
                    sub_02093E7C(arg0, i);
                    return 1;
                }
            } else {
                u32 x = arg0->unk_4698;
                u8 x0 = r->unk_0;
                u8 x1 = r->unk_2;
                u8 y0 = r->unk_1;
                if (arg0->unk_4694 - y0 < (u32)(r->unk_3 - y0) && x - x0 < x1 - x0) {
                    sub_02094F5C(arg0, i);
                    sub_02093E7C(arg0, i);
                    return 1;
                }
            }
        }
    } else if (arg0->unk_469C == 2) {
        s32 x = arg0->unk_4698;
        u8 x0 = arg0->unk_46A8;
        u8 y0 = arg0->unk_46A9;
        u8 x1 = arg0->unk_46AA;
        s32 y = arg0->unk_4694;

        if ((u32)(y - y0) < (u32)(arg0->unk_46AB - y0) && (u32)(x - x0) < (u32)(x1 - x0)) {
            sub_02094F5C(arg0, arg0->unk_4684);
            sub_020956B8(arg0);
            return 2;
        }
        n = arg0->unk_D;
        rects = arg0->unk_46A4;
        for (i = 0; i < n; i++) {
            UnkStruct_020932E0_Rect8 *r = &rects[i];
            if (r->unk_4 == 0) {
                u8 rx0 = r->unk_0;
                u8 ry0 = r->unk_1;
                if ((u32)(y - ry0) < (u32)(r->unk_3 - ry0) && (u32)(x - rx0) < (u32)(r->unk_2 - rx0)) {
                    sub_02093F84(arg0, arg0->unk_4684, i);
                    return 3;
                }
            }
        }
    } else {
        GF_AssertFail();
    }
    return 0;
}
#endif

void sub_02093E7C(UnkStruct_020932E0 *arg0, u8 arg1) {
    u8 i;
    VecFx32 pos;

    PlaySE(0x5EA);
    arg0->unk_46A4[arg1].unk_4 = 1;
    sub_02094668(arg0, arg1, arg0->unk_4684, 0);
    for (i = 0; i < arg0->unk_D; i++) {
        if (arg0->unk_8D0[i].unk_4 == -1) {
            pos = arg0->unk_4688;
            pos.x -= 2 << 14;
            pos.y -= 1 << 14;
            Sprite_SetMatrix(arg0->unk_8D0[i].unk_0, &pos);
            Sprite_SetDrawFlag(arg0->unk_8D0[i].unk_0, TRUE);
            arg0->unk_8D0[i].unk_4 = arg0->unk_4684;
            arg0->unk_8D0[i].unk_8 = arg0->unk_F;
            arg0->unk_E++;
            Sprite_SetOamMode(arg0->unk_198[arg0->unk_4684].unk_0, GX_OAM_MODE_XLU);
            arg0->unk_884[arg1].unk_4 = arg0->unk_4684;
            arg0->unk_884[arg1].unk_0 = arg0->unk_F;
            arg0->unk_884[arg1].unk_8 = i;
            arg0->unk_884[arg1].unk_C = 1;
            arg0->unk_46B0 = arg1;
            return;
        }
    }
}
