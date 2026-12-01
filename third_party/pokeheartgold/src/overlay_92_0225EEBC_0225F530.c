#include "global.h"

#include "field/overlay_01_021FB878.h"

#include "overlay_92.h"
#include "screen_fade.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "unk_02018000.h"
#include "overlay_92_unk_struct_ov116_02262d08.h"
#include "overlay_92_unk_struct_ov116_02262a8c.h"

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

extern s32 ov92_02263CD0[];
extern s32 ov92_02263CD4[];

void ov92_022630E8(UnkUnion_ov116_02266FEC *param0);

void ov92_0225F530(SysTask *param0, void *param1);

void ov92_0225F530(SysTask *task, void *param1) {
    UnkStruct_ov116_02262D08 *work = param1;
    UnkStruct_ov116_0226501C *model1 = work->unk_34;
    UnkStruct_ov116_0226501C *model2 = work->unk_38;
    UnkStruct_ov116_022649E4 *gfx;
    s32 var_r3;
    s32 temp_r1;
    u32 temp_r0;

    if ((IsPaletteFadeFinished() == 0) || (gfx = work->unk_3C, (gfx->unk_2C.unk_00 == 1))) {
        ov92_0225DA2C(model1);
        ov92_0225DA2C(model2);
        sub_020180F8(&model1->unk_88[0], &work->unk_3C->unk_24);
        sub_020180F8(&model1->unk_88[1], &work->unk_3C->unk_24);
        sub_020180F8(&model2->unk_88[0], &work->unk_3C->unk_24);
        sub_020180F8(&model2->unk_88[1], &work->unk_3C->unk_24);
        work->unk_30 = 0;
        SysTask_Destroy(task);
        return;
    }
    temp_r1 = *work->unk_2C;
    var_r3 = temp_r1 - 1;
    if ((var_r3 < 0) || (var_r3 > 4)) {
        var_r3 = 0;
    }
    temp_r0 = work->unk_00;
    switch (temp_r0) {
    case 0:
        ov92_0225D9A8(model1, gfx->unk_00, ov92_02263CD0[var_r3 * 2]);
        ov92_0225D9B4(model1, work->unk_40);
        work->unk_00++;
        return;
    case 1:
        sub_020180BC(&model1->unk_88[0], &model1->unk_78, gfx->unk_00, 0x27, HEAP_ID_113, &gfx->unk_24);
        gfx = work->unk_3C;
        sub_020180BC(&model1->unk_88[1], &model1->unk_78, gfx->unk_00, 0x28, HEAP_ID_113, &gfx->unk_24);
        sub_020181D4((NNSG3dRenderObj *)model1, &model1->unk_88[0]);
        sub_020181D4((NNSG3dRenderObj *)model1, &model1->unk_88[1]);
        sub_02018198(&model1->unk_88[0], 0);
        sub_02018198(&model1->unk_88[1], 0);
        sub_020182A0(model1, 0);
        model1->unk_1EC = 0;
        ov92_022630E8(&model1->unk_190);
        ov92_022630E8(&model1->unk_1A0);
        ov92_02260428(model1, 0, 0, 5, 5, 0.8f, 0);
        ov92_02260428(model1, 0, 0, -5, -5, 0.8f, 0);
        work->unk_00++;
        return;
    case 2:
        ov92_0225D9A8(model2, gfx->unk_00, ov92_02263CD4[var_r3 * 2]);
        ov92_0225D9B4(model2, work->unk_40);
        work->unk_00++;
        return;
    case 3:
        sub_020180BC(&model2->unk_88[0], &model2->unk_78, gfx->unk_00, 0x29, HEAP_ID_113, &gfx->unk_24);
        gfx = work->unk_3C;
        sub_020180BC(&model2->unk_88[1], &model2->unk_78, gfx->unk_00, 0x2A, HEAP_ID_113, &gfx->unk_24);
        sub_020181D4((NNSG3dRenderObj *)model2, &model2->unk_88[0]);
        sub_020181D4((NNSG3dRenderObj *)model2, &model2->unk_88[1]);
        sub_02018198(&model2->unk_88[0], 0);
        sub_02018198(&model2->unk_88[1], 0);
        sub_020182A0(model2, 1);
        model2->unk_1EC = 1;
        ov92_022630E8(&model2->unk_190);
        ov92_022630E8(&model2->unk_1A0);
        ov92_02260428(model2, 0, 0, 5, 5, 0.8f, 0);
        ov92_02260428(model2, 0, 0, -5, -5, 0.8f, 0);
        if (work->unk_40 != 0) {
            sub_020182A8(model1, 0, -0x8000, 0);
            sub_020182A8(model2, 0, -0x8000, 0);
            model1->unk_1E0.y = -0x8000;
            model2->unk_1E0.y = -0x8000;
        }
        work->unk_00++;
        return;
    case 4:
        if (model2->unk_1EC == 0) {
            sub_020182A0(model1, 1);
            sub_020182A0(model2, 0);
            model1->unk_1EC = 1;
            work->unk_00++;
            return;
        }
        return;
    case 5:
        if (temp_r1 == 0) {
            work->unk_00 = 0xFFU;
        } else if (work->unk_28 != temp_r1) {
            ov92_0225DA2C(model1);
            ov92_0225DA2C(model2);
            sub_020180F8(&model1->unk_88[0], &work->unk_3C->unk_24);
            sub_020180F8(&model1->unk_88[1], &work->unk_3C->unk_24);
            sub_020180F8(&model2->unk_88[0], &work->unk_3C->unk_24);
            sub_020180F8(&model2->unk_88[1], &work->unk_3C->unk_24);
            work->unk_00 = 0U;
        }
        work->unk_28 = *work->unk_2C;
        return;
    default:
        ov92_0225DA2C(model1);
        ov92_0225DA2C(model2);
        sub_020180F8(&model1->unk_88[0], &work->unk_3C->unk_24);
        sub_020180F8(&model1->unk_88[1], &work->unk_3C->unk_24);
        sub_020180F8(&model2->unk_88[0], &work->unk_3C->unk_24);
        sub_020180F8(&model2->unk_88[1], &work->unk_3C->unk_24);
        work->unk_30 = 0;
        SysTask_Destroy(task);
        break;
    }
}
