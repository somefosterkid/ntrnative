#include "global.h"

#include "error_handling.h"
#include "unk_struct_ov96_0220b148.h"
#include "overlay_96_app_0220a87c.h"

s32 ov96_0220B0A4(UnkStruct_ov96_0220B148 *, s32);

s32 ov96_0220A8CC(Ov96App_0220A87C *arg0, s32 arg1);

s32 ov96_0220A8CC(Ov96App_0220A87C *arg0, s32 arg1) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    if (((u32)(arg0->unk_180 << 0x18) >> 0x1C) == 0) {
        GF_AssertFail();
    }
    if (ov96_0220B0A4(arg0->unk_154[((u32)(arg0->unk_180 << 0x18) >> 0x1C) - 1], arg1) != 0) {
        return 1;
    }
    return 0;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "touchscreen.h"

extern s16 ov96_0221CDD8[4][2];

void ov96_0220B148(UnkStruct_ov96_0220B148 *param_1, s16 *param_2, s16 *param_3);
BOOL ov96_0220A910(Ov96App_0220A87C *app);

// Touch test against the quad (4 corners around the slot position) with the edge lines evaluated at the touch x.
BOOL ov96_0220A910(Ov96App_0220A87C *app) {
    s16 pos[2];
    u32 touchX;
    u32 touchY;
    s32 posA;
    s32 tx;
    s32 ty;
    s32 yA;
    s32 yB;
    VecFx32 pts[4];
    s32 i;
    s32 slot;

    if (app == NULL) {
        GF_AssertFail();
    }
    if ((app->unk_180 & 0xF) == 1) {
        return FALSE;
    }
    slot = ((u32)app->unk_180 << 24) >> 28;
    if (slot == 0) {
        GF_AssertFail();
    }
    ov96_0220B148(app->unk_154[((u32)app->unk_180 << 24 >> 28) - 1], &pos[1], &pos[0]);
    System_GetTouchNewCoords(&touchX, &touchY);
    posA = pos[0];
    if (touchY < (u32)(posA - 0x12) || touchY > (u32)(posA + 0xC)) {
        return FALSE;
    }
    tx = touchX << 12;
    ty = touchY << 12;
    for (i = 0; i < 4; i++) {
        pts[i].x = (pos[1] + ov96_0221CDD8[i][0]) << 12;
        pts[i].y = (pos[0] + ov96_0221CDD8[i][1]) << 12;
    }
    yA = FX_Div(FX_Mul(tx - pts[0].x, pts[1].y - pts[0].y), pts[1].x - pts[0].x) + pts[0].y;
    yB = FX_Div(FX_Mul(tx - pts[2].x, pts[3].y - pts[2].y), pts[3].x - pts[2].x) + pts[2].y;
    if (tx < pts[1].x || tx > pts[2].x) {
        if (ty < yA || tx < pts[0].x || tx > pts[1].x) {
            if (ty > yB || tx < pts[2].x || tx > pts[3].x) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
#endif
