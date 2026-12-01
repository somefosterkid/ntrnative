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
BOOL ov92_02260428(UnkStruct_ov116_0226501C *param0, int param1, int param2, int param3, int param4, f32 param5, BOOL param6);
void ov92_022630E8(UnkUnion_ov116_02266FEC *param0);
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

void ov92_0225EBE0(UnkStruct_ov116_02262A8C *param0);

void ov92_0225EBE0(UnkStruct_ov116_02262A8C *param0) {
    int v0;

    param0->unk_1FB0.x = 0;
    param0->unk_1FB0.y = ((fx32)(((100) > 0) ? ((100) * (1 << 12) + 0.5f) : ((100) * (1 << 12) - 0.5f)));
    param0->unk_1FB0.z = 0;
    param0->unk_308[0].unk_1FC = 0.0f;
    param0->unk_308[0].unk_200 = 0.0f;
    param0->unk_FC.unk_1FC = 0.0f;
    param0->unk_FC.unk_200 = 0.0f;
    param0->unk_308[0].unk_1F8 = 0;
    param0->unk_FC.unk_1F8 = 0;

    ov92_022630E8(&param0->unk_FC.unk_190);
    ov92_022630E8(&param0->unk_FC.unk_1A0);
    ov92_022630E8(&param0->unk_308[0].unk_190);
    ov92_022630E8(&param0->unk_308[0].unk_1A0);
    ov92_022630E8(&param0->unk_92C.unk_190);
    ov92_022630E8(&param0->unk_92C.unk_1A0);

    for (v0 = 0; v0 < 8; v0++) {
        ov92_022630E8(&param0->unk_B38[v0].unk_190);
        ov92_022630E8(&param0->unk_B38[v0].unk_1A0);
        ov92_02260428(&param0->unk_B38[v0], 0, 0, +5, +5, (0.80), 0);
        ov92_02260428(&param0->unk_B38[v0], 0, 0, -5, -5, (0.80), 0);
    }

    ov92_02260428(&param0->unk_FC, 0, 0, +5, +5, (2.35 * 0.80), 0);
    ov92_02260428(&param0->unk_FC, 0, 0, -5, -5, (2.35 * 0.80), 0);
    ov92_02260428(&param0->unk_308[0], 0, 0, +5, +5, (0.80), 0);
    ov92_02260428(&param0->unk_308[0], 0, 0, -5, -5, (0.80), 0);
    ov92_02260428(&param0->unk_92C, 0, 0, +5, +5, (2.35 * 0.80), 0);
    ov92_02260428(&param0->unk_92C, 0, 0, -5, -5, (0.80), 0);
}
