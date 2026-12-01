#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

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

void sub_020182B0(const Field3dObject *obj, fx32 *outX, fx32 *outY, fx32 *outZ);

void ov49_02259154(const UnkStruct_ov70_0225CC54 *param0, VecFx32 *param1);

void ov49_0226540C(UnkStruct_ov70_022692B4 *param0, fx32 param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, s32 param7);

void ov49_022655F4(UnkStruct_ov70_0226949C *param0, u16 param1, u16 param2, fx32 param3);

BOOL ov49_0226786C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

extern const u8 ov49_0226A450[3];

void ov49_02266F14(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02266F14(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    VecFx32 v0;
    VecFx32 v1;
    int v2;
    u32 v3;

    ov49_02259154(param1->unk_08, &v0);
    ov49_0226540C(&param1->unk_954.val1.unk_B0, v0.x, v0.x, v0.y, v0.y - FX32_CONST(ov49_0226A450[param1->unk_954.val1.unk_01 - 1]), v0.z, v0.z, 10);

    param1->unk_954.val1.unk_02 = 0;
    param1->unk_954.val1.unk_00 = 0;

    for (v2 = 0; v2 < param1->unk_954.val1.unk_01; v2++) {
        sub_020182B0(&param1->unk_0C[v2], &v0.x, &v0.y, &v0.z);
        v3 = param1->unk_954.val1.unk_0C[v2];

        switch (v3) {
        case 0:
            v1.x = v0.x;
            v1.y = v0.y + (FX32_CONST(64));
            v1.z = v0.z - (FX32_CONST(64));
            break;
        case 1:
            v1.x = v0.x + (FX32_CONST(64));
            v1.y = v0.y + (FX32_CONST(64));
            v1.z = v0.z;
            break;
        case 2:
            v1.x = v0.x - (FX32_CONST(64));
            v1.y = v0.y + (FX32_CONST(64));
            v1.z = v0.z;
            break;
        }

        ov49_0226540C(&param1->unk_954.val1.unk_38[v2], v0.x, v1.x, v0.y, v1.y, v0.z, v1.z, (10 + 16));
        ov49_022655F4(&param1->unk_954.val1.unk_14[v2], 0, (15 * 182), (FX32_CONST(6)));
        ov49_0226786C(param0, param1, v2, 3);
    }

    param1->unk_954.val1.unk_10 = 0;
}
