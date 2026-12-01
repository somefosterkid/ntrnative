#include "global.h"

#include "error_handling.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

void sub_020181B0(void *, void *);

void ov49_02265980(u8 *param_1, u8 *param_2, u32 param_3, u8 *param_4);

struct UnkStruct_ov66_0222DFF8_t;
struct UnkStruct_ov70_0225C894_t;
struct UnkStruct_ov70_0225CA20_t;
struct UnkStruct_ov70_0225CC54_t;
struct UnkStruct_ov70_02260AD4_t;
struct UnkStruct_ov70_02269204_t;
typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;
typedef struct UnkStruct_ov70_02269204_t UnkStruct_ov70_02269204;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
void sub_02018198(Field3DModelAnimation *anim, fx32 frame);
void sub_020181D4(Field3dObject *obj, Field3DModelAnimation *anim);
void sub_020181E0(Field3dObject *obj, Field3DModelAnimation *anim);
void sub_020181EC(Field3dObject *obj);
BOOL sub_020182A4(const Field3dObject *obj);
void ov49_022659D0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

void ov49_02265980(u8 *param_1, u8 *param_2, u32 param_3, u8 *param_4) {
    if ((0x11 + 1) <= param_3) {
        GF_AssertFail();
    }
    if ((*((s32 *)((param_2 + 0x87c) + (param_3 * 4)))) != 0) {
        GF_AssertFail();
    }
    *((u8 **)((param_2 + 0x87c) + (param_3 * 4))) = param_4;
    sub_020181B0((param_2 + 0xc) + (param_3 * 0x78), (param_1 + 0x10550) + (((u32)(*param_4)) * 0x10));
    return;
}

void ov49_022659D0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    BOOL v0;
    void *v1;
    Field3dModel *v2;
    Field3DModelAnimation *v3;
    int v4;

    GF_ASSERT(param1->unk_87C[param2] != NULL);

    if (sub_020182A4(&param1->unk_0C[param2]) == 0) {
        return;
    }

    v1 = param0->unk_10640[param1->unk_87C[param2]->unk_01];
    v2 = &param0->unk_10550[param1->unk_87C[param2]->unk_00];
    v2->texture = NNS_G3dGetTex(v1);
    v0 = NNS_G3dForceBindMdlTex(v2->model, v2->texture, 0, 0);
    GF_ASSERT(v0);

    v0 = NNS_G3dForceBindMdlPltt(v2->model, v2->texture, 0, 0);
    GF_ASSERT(v0);

    for (v4 = 0; v4 < 2; v4++) {
        if (param1->unk_87C[param2]->unk_02[v4] != 17) {
            v3 = &param0->unk_106DC[param1->unk_87C[param2]->unk_02[v4]];
            sub_020181D4(&param1->unk_0C[param2], v3);
            sub_02018198(v3, param1->unk_8C4[param2][v4]);
        } else {
            break;
        }
    }

    NNS_G3dMdlSetMdlPolygonIDAll(v2->model, param1->unk_04);
    sub_020181EC(&param1->unk_0C[param2]);

    for (v4 = 0; v4 < 2; v4++) {
        if (param1->unk_87C[param2]->unk_02[v4] != 17) {
            v3 = &param0->unk_106DC[param1->unk_87C[param2]->unk_02[v4]];
            sub_020181E0(&param1->unk_0C[param2], v3);
        } else {
            break;
        }
    }

    NNS_G3dReleaseMdlTex(v2->model);
    NNS_G3dReleaseMdlPltt(v2->model);

    v2->texture = NULL;
}
