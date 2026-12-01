#include "global.h"

#include "unk_02012DD8.h"
#include "screen_fade_fx.h"
#include "bg_window.h"
#include "screen_fade_internal.h"


s32 sub_02013004(s32, s32, s32, s32, s32, s32, s32 *, s32 *);

void sub_020131F4(GXWndMask windowMask, enum GFScreen screen);
void sub_02013220(int wnd, BOOL applyColorEffect, int windowID, enum GFScreen screen);
void sub_020132A8(int wnd, BOOL applyColorEffect, enum GFScreen screen);

void sub_020131AC(CircleWipe *wipe) {
    s32 v1;
    s32 v0;
    s32 i;
    UnkStruct_02010FC0 *buf;

    buf = sub_02010EE0(&wipe->unk_00, 0);
    i = 0;
    do {
        sub_02013004(wipe->unk_14, wipe->unk_0C, wipe->unk_10, i, wipe->unk_18, wipe->unk_1C, &v1, &v0);
        buf->unk_300[0][i] = v1;
        buf->unk_300[1][i] = v0;
        i += 1;
    } while (i < 0xC0);
}

void sub_020131F4(GXWndMask windowMask, enum GFScreen screen) {
    if (screen == SCREEN_MAIN) {
        GX_SetVisibleWnd(windowMask);
    } else {
        GXS_SetVisibleWnd(windowMask);
    }
}

void sub_02013220(int wnd, BOOL applyColorEffect, int windowID, enum GFScreen screen) {
    if (windowID == HW_WINDOW_WND0) {
        if (screen == SCREEN_MAIN) {
            G2_SetWnd0InsidePlane(wnd, applyColorEffect);
        } else {
            G2S_SetWnd0InsidePlane(wnd, applyColorEffect);
        }
    } else {
        if (screen == SCREEN_MAIN) {
            G2_SetWnd1InsidePlane(wnd, applyColorEffect);
        } else {
            G2S_SetWnd1InsidePlane(wnd, applyColorEffect);
        }
    }
}

void sub_020132A8(int wnd, BOOL applyColorEffect, enum GFScreen screen) {
    if (screen == SCREEN_MAIN) {
        G2_SetWndOutsidePlane(wnd, applyColorEffect);
    } else {
        G2S_SetWndOutsidePlane(wnd, applyColorEffect);
    }
}
