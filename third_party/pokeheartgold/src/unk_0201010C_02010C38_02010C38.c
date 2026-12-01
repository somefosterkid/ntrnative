#include "global.h"

#include "screen_fade_fx.h"

static inline void WipeScanWnd_SetLine(UnkStruct_02010588 *scan, s32 index, s32 line) {
    UnkStruct_02010FC0 *buf = sub_02010EE0(scan, index);
    s32 screen = scan->screen;
    s16 right = buf->unk_00[1][line];
    s16 left = buf->unk_00[0][line];

    if (buf->unk_600 == 0) {
        if (screen == 0) {
            if (GX_IsHBlank()) {
                G2_SetWnd0Position(left, 0, right, 192);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0Position(left, 0, right, 192);
            }
        }
    } else {
        if (screen == 0) {
            if (GX_IsHBlank()) {
                G2_SetWnd1Position(left, 0, right, 192);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1Position(left, 0, right, 192);
            }
        }
    }
}


void sub_02010C38(void *data) {
    UnkStruct_02010588 *scan = data;
    if (scan == NULL) {
        GF_AssertFail();
    }
    s32 line = GX_GetVCount();

    if (line < 192) {
        line++;
        if (line > 191) {
            line -= 192;
        }
        if (scan->unk_04 == 1) {
            WipeScanWnd_SetLine(scan, 0, line);
        } else {
            WipeScanWnd_SetLine(scan, 0, line);
            WipeScanWnd_SetLine(scan, 1, line);
        }
    }
}
