#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02035900.h"
#include "overlay_92_unk_struct_ov116_02262d08.h"
#include "overlay_92_unk_struct_ov116_02265d84.h"
#include "overlay_73_wifi_battle_tower_app_state.h"
#include "overlay_92_unk_struct_ov116_02262a8c.h"

struct G3DPipelineBuffers;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
SysTask *SysTask_ExecuteOnVBlank(SysTaskFunc callback, void *param, u32 priority);
static inline void inline_ov61_0222C3B0_sub_1(UnkStruct_ov61_0222C3B0 *);
static inline void inline_ov61_0222C3B0_sub(SysTask *, void *);
static inline void inline_ov61_0222C3B0(UnkStruct_ov61_0222C3B0 *param0, NARC *param1, int param2, enum HeapID heapID) {
    NNSG2dPaletteData *v0;
    void *v1;

    MI_CpuClear8(param0, sizeof(UnkStruct_ov61_0222C3B0));

    v1 = GfGfxLoader_GetPlttDataFromOpenNarc(param1, param2, &v0, heapID);

    MI_CpuCopy16(&((u16 *)(v0->pRawData))[0 * 16], param0->unk_08, 4 * 0x20);
    MI_CpuCopy16(&((u16 *)(v0->pRawData))[0 * 16], param0->unk_88, 4 * 0x20);
    Heap_Free(v1);
    inline_ov61_0222C3B0_sub_1(param0);

    param0->unk_04 = 1;
    param0->unk_00 = SysTask_ExecuteOnVBlank(inline_ov61_0222C3B0_sub, param0, 20);
}
static inline void inline_ov61_0222C3B0_sub_1(UnkStruct_ov61_0222C3B0 *param0) {
    int v0, v1, v2, v3, v4, v5;
    v1 = 0;

    for (v0 = 0; v0 < 4 - 1; v0++) {
        v2 = v0 + 1;
        v3 = 0;
        v5 = 0;
        do {
            ((v1 < (((16 << 8) / 0x300 + 2) * (4 - 1))) ? (void)0 : GF_AssertFail());
            for (v4 = 1; v4 < 1 + 15; v4++) {
                BlendPalette(&param0->unk_08[v0][v4], &param0->unk_88[v1][v4], 1, v3 >> 8, param0->unk_08[v2][v4]);
            }
            v1++;
            if (v5 == 1) {
                break;
            }
            v3 += 0x300;
            if (v3 >= (16 << 8)) {
                v3 = (16 << 8);
                v5 = 1;
            }
        } while (1);
    }
    DC_FlushRange(param0->unk_88, (((16 << 8) / 0x300 + 2) * (4 - 1)) * 16 * sizeof(u16));
}
static inline void inline_ov61_0222C3B0_sub(SysTask *param0, void *param1) {
    UnkStruct_ov61_0222C3B0 *v0 = param1;

    if (v0->unk_04 == 0) {
        return;
    }

    v0->unk_32B ^= 1;

    if (v0->unk_32B & 1) {
        return;
    }

    GX_LoadBGPltt((const void *)v0->unk_88[v0->unk_328], 0 * 0x20, 1 * 0x20);
    GXS_LoadBGPltt((const void *)v0->unk_88[v0->unk_328], 0 * 0x20, 1 * 0x20);

    if (v0->unk_32A == 0) {
        v0->unk_328++;
        if (v0->unk_328 >= (((16 << 8) / 0x300 + 2) * (4 - 1))) {
            v0->unk_328 = (((16 << 8) / 0x300 + 2) * (4 - 1)) - 2;
            v0->unk_32A ^= 1;
        }
    } else {
        v0->unk_328--;
        if (v0->unk_328 < 0) {
            v0->unk_328 = 1;
            v0->unk_32A ^= 1;
        }
    }
}
static BOOL ov92_0225F968(UnkStruct_ov116_02262A8C *param0, int param1, int *param2);
void ov92_0225DF58(UnkStruct_ov116_02262A8C *param0, int param1, int param2);
int ov92_0225DFA4(UnkStruct_ov116_02262A8C *param0, int param1);
void ov92_0225EDB4(UnkStruct_ov116_02262A8C *param0, int param1);
void ov92_0225EE04(UnkStruct_ov116_02262A8C *param0, int param1);
void ov92_0225EBE0(UnkStruct_ov116_02262A8C *param0);
BOOL ov92_0225ED68(UnkStruct_ov116_02262A8C *param0, int *param1);
void ov92_0225ED80(UnkStruct_ov116_02262A8C *param0);
void ov92_0225FC9C(UnkStruct_ov116_02262A8C *param0);
void ov92_0225FEB4(UnkStruct_ov116_02262A8C *param0);
void ov92_0225FF1C(UnkStruct_ov116_02262A8C *param0);
extern const s16 Unk_ov116_02267C4C[29];
void ov92_0225EEBC(UnkStruct_ov116_02262A8C *param0);
void ov92_0225F878(UnkStruct_ov116_02262A8C *param0);

BOOL ov92_0225F8EC(UnkStruct_ov116_02262A8C *param0);
static BOOL ov92_0225F968(UnkStruct_ov116_02262A8C *param0, int param1, int *param2);
void ov92_0225F9C4(UnkStruct_ov116_02262A8C *param0);
void ov92_0225FAB8(UnkStruct_ov116_02262A8C *param0);

BOOL ov92_0225F8EC(UnkStruct_ov116_02262A8C *param0) {
    switch (param0->unk_279C.unk_38) {
    case ((4 * 30) - 1):
        param0->unk_279C.unk_08 = 1;
        break;
    case ((9 * 30) - 1):
        param0->unk_279C.unk_08 = 2;
        break;
    case ((14 * 30) - 1):
        param0->unk_279C.unk_08 = 3;
        break;
    case ((19 * 30) - 1):
        param0->unk_279C.unk_08 = 4;
        break;
    case ((24 * 30) - 1):
        param0->unk_279C.unk_08 = 5;
        break;
    case 0:
        param0->unk_279C.unk_08 = 0;
        break;
    }

    return ov92_0225F968(param0, param0->unk_279C.unk_38, &param0->unk_279C.unk_0C);
}

static BOOL ov92_0225F968(UnkStruct_ov116_02262A8C *param0, int param1, int *param2) {
    switch (param1) {
    case ((30 * 10) - 1):
        *param2 = 1;
        return 1;
    case ((30 * 20) - 1):
        *param2 = 2;
        return 1;
    case ((30 * 30) - 1):
        *param2 = 3;
        return 1;
    case ((30 * 40) - 1):
        *param2 = 4;
        return 1;
    case 0:
        *param2 = 0;
        break;
    }

    return 0;
}

void ov92_0225F9C4(UnkStruct_ov116_02262A8C *param0) {
    int v0;
    int v1 = param0->unk_04;

    for (v0 = 0; v0 < v1; v0++) {
        if (v0 == param0->unk_00) {
            continue;
        }

        switch (param0->unk_2858[v0].unk_00) {
        case 0:
            if (ov92_0225DFA4(param0, v0) != 1) {
                ov92_0225DF58(param0, v0, 1);
            }

            if (ov92_0225F968(param0, param0->unk_279C.unk_20[v0], &param0->unk_279C.unk_28[v0])) {
                ov92_0225EE04(param0, v0);
            }

            param0->unk_279C.unk_20[v0]++;
            break;
        case 1:
            param0->unk_279C.unk_1E = 0;
            param0->unk_279C.unk_20[v0] = 0;
            param0->unk_279C.unk_28[v0] = 0;
            param0->unk_2018.unk_28 = 0;

            if (ov92_0225DFA4(param0, v0) != 3) {
                if (param0->unk_2874 == 0) {
                    ov92_0225DF58(param0, v0, 3);
                    ov92_0225EDB4(param0, v0);
                    param0->unk_2874 = 1;
                }
            }
            break;
        case 2:
            param0->unk_2874 = 0;
            param0->unk_279C.unk_1E = 0;
            param0->unk_279C.unk_20[v0] = 0;
            param0->unk_279C.unk_28[v0] = 0;
            param0->unk_2858[v0].unk_00 = 0;
            break;
        }
    }
}

void ov92_0225FAB8(UnkStruct_ov116_02262A8C *param0) {
    switch (param0->unk_2858[param0->unk_00].unk_00) {
    case 0:
        if (ov92_0225ED68(param0, 0L)) {
            param0->unk_279C.unk_1C = 0;
            ov92_0225EEBC(param0);
            ov92_0225FEB4(param0);
            param0->unk_2858[param0->unk_00].unk_00 = 1;

            sub_02037030(24, &param0->unk_2858[param0->unk_00], sizeof(UnkStruct_ov116_02260490));

            param0->unk_279C.unk_38 = 0;
            param0->unk_279C.unk_1E = 0;
            param0->unk_2018.unk_28 = 0;
        } else {
            ov92_0225ED80(param0);
            ov92_0225FC9C(param0);
            ov92_0225FF1C(param0);
            ov92_0225F878(param0);
            param0->unk_279C.unk_20[param0->unk_00]++;
        }
        break;
    case 1:
        if ((++param0->unk_279C.unk_1C) >= (30 * 3)) {
            param0->unk_2858[param0->unk_00].unk_00 = 2;
        }

        param0->unk_279C.unk_38 = 0;
        param0->unk_279C.unk_1E = 0;
        param0->unk_279C.unk_20[param0->unk_00] = 0;
        break;
    case 2:
        if (param0->unk_279C.unk_1C != 0) {
            param0->unk_279C.unk_38 = 0;
            param0->unk_279C.unk_1E = 0;
            param0->unk_279C.unk_1C = 0;
            param0->unk_279C.unk_20[param0->unk_00] = 0;

            if (param0->unk_279C.unk_18 != param0->unk_279C.unk_14) {
                param0->unk_279C.unk_14 = param0->unk_279C.unk_18;
            }

            ov92_0225EBE0(param0);
            sub_02037030(24, &param0->unk_2858[param0->unk_00], sizeof(UnkStruct_ov116_02260490));
        } else {
            param0->unk_2858[param0->unk_00].unk_00 = 0;
        }
        break;
    case 3:
        if ((++param0->unk_279C.unk_1C) >= (sizeof(Unk_ov116_02267C4C) / sizeof(*(Unk_ov116_02267C4C)))) {
            param0->unk_279C.unk_1C = 0;
            ov92_0225EBE0(param0);
            param0->unk_2858[param0->unk_00].unk_00 = 0;
        }

        break;
    }
}
