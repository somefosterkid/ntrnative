#include "global.h"
#include "screen_fade_internal.h"

#include "screen_fade_fx.h"

#include "heap.h"
#include "sys_task.h"


struct SysTask;
struct SysTaskQueue;
enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};
void SysTask_Destroy(SysTask *task);

void sub_02010ED0(UnkStruct_02010588 *param0) {
    Heap_Free(param0->unk_00);
    param0->unk_00 = NULL;
}

static inline void inline_0201035C_sub(int param0, int param1, int param2, int param3, int param4, enum DSScreen screen) {
    if (param4 == 0) {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0Position(param0, param1, param2, param3);
            }
        }
    } else {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1Position(param0, param1, param2, param3);
            }
        }
    }
}

static inline void inline_020107D8_sub(int param0, BOOL param1, enum DSScreen screen) {
    if (screen == DS_SCREEN_MAIN) {
        if (GX_IsHBlank()) {
            G2_SetWndOutsidePlane(param0, param1);
        }
    } else {
        if (GX_IsHBlank()) {
            G2S_SetWndOutsidePlane(param0, param1);
        }
    }
}

static inline void inline_020107D8_sub_1(int param0, BOOL param1, int param4, enum DSScreen screen) {
    if (param4 == 0) {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0InsidePlane(param0, param1);
            }
        }
    } else {
        if (screen == DS_SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1InsidePlane(param0, param1);
            }
        }
    }
}

UnkStruct_02010FC0 *sub_02010EE0(UnkStruct_02010588 *param0, int param1) {
    ((param0->unk_04 > param1) ? (void)0 : GF_AssertFail());
    return param0->unk_00 + param1;
}

void sub_02010F00(SysTask *param0, void *param1) {
    UnkStruct_02010588 *v0 = (UnkStruct_02010588 *)param1;
    UnkStruct_02010FC0 *v1;
    int v2;

    for (v2 = 0; v2 < v0->unk_04; v2++) {
        v1 = sub_02010EE0(v0, v2);
        memcpy(v1->unk_00, v1->unk_300, sizeof(short) * 2 * 192);
    }

    SysTask_Destroy(param0);
}

void sub_02010F34(int arg0, HardwareWindowSettings *arg1, enum DSScreen arg2) {
    if (arg0 == 0) {
        sub_02013424(arg1, GX_WNDMASK_NONE, arg2);
        return;
    }
    sub_02013424(arg1, GX_WNDMASK_W0, arg2);
    sub_02013440(arg1, 0x3F, 0, HW_WINDOW_WND0, arg2);
    sub_02013488(arg1, 0, 0, 0, 0, HW_WINDOW_WND0, arg2);
    sub_02013468(arg1, 0x20, 0, arg2);
}
