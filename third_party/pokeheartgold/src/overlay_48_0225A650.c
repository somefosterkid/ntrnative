#include "global.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "overlay_48.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

void ov48_0225A650(void *arg0, s32 arg1, s32 arg2);

struct G3DPipelineBuffers;
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
void ov48_0225A6DC(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, u32 param2);
void ov48_0225A768(UnkStruct_ov69_0225E084 *param0);

void ov48_0225A650(void *arg0, s32 arg1, s32 arg2) {
    s32 v0;
    s32 v1;

    v0 = arg1;
    v1 = arg2;
    if (v0 < 0) {
        v0 = 0;
    }
    if (v1 < 0) {
        v1 = 0;
    }
    *(s16 *)arg0 = 1;
    *(s16 *)((u8 *)arg0 + 4) = (s16)v0;
    *(s16 *)((u8 *)arg0 + 6) = (s16)v1;
}

void ov48_0225A668(void *arg0, s32 arg1, s32 arg2);

void ov48_0225A668(void *arg0, s32 arg1, s32 arg2) {
    s32 v0;
    s32 v1;

    v0 = arg1;
    v1 = arg2;
    if (v0 < 0) {
        v0 = 0;
    }
    if (v1 < 0) {
        v1 = 0;
    }
    *(s16 *)((u8 *)arg0 + 2) = 1;
    *(s16 *)((u8 *)arg0 + 8) = (s16)v0;
    *(s16 *)((u8 *)arg0 + 0xA) = (s16)v1;
}

void ov48_0225A680(SysTask *param0, void *param1) {
    UnkStruct_ov69_0225E478 *v0 = param1;

    if (v0->unk_00) {
        G2S_SetWnd0Position(0, v0->unk_04, 255, v0->unk_06);
        v0->unk_00 = 0;
    }

    if (v0->unk_02) {
        G2S_SetWnd1Position(0, v0->unk_08, 255, v0->unk_0A);
        v0->unk_02 = 0;
    }
}

void ov48_0225A6DC(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, u32 param2) {
    int v0;
    int v1 = ((10 + (18 + 12)) + (27 * 4));

    for (v0 = 0; v0 < 3; v0++) {
        AddWindowParameterized(param1->unk_00, &param0->unk_168[v0], 5, 0, 0 + (6 * v0), 27, 6, 14, v1);

        v1 += (27 * 6);

        FillWindowPixelBuffer(&param0->unk_168[v0], 0);
        CopyWindowToVram(&param0->unk_168[v0]);
    }

    AddWindowParameterized(param1->unk_00, &param0->unk_198, 5, 0, 0, 27, 6, 14, (10 + (18 + 12)) + (27 * 4));
    FillWindowPixelBuffer(&param0->unk_198, 0);
}

void ov48_0225A768(UnkStruct_ov69_0225E084 *param0) {
    int v0;

    for (v0 = 0; v0 < 3; v0++) {
        RemoveWindow(&param0->unk_168[v0]);
    }

    RemoveWindow(&param0->unk_198);
}
