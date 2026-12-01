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

void sub_020182A0(Field3dObject *obj, BOOL visible);

void sub_020182A8(Field3dObject *obj, fx32 x, fx32 y, fx32 z);

void ov49_02259154(const UnkStruct_ov70_0225CC54 *param0, VecFx32 *param1);

void ov49_0226540C(UnkStruct_ov70_022692B4 *param0, fx32 param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, s32 param7);

void ov49_02265980(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, const UnkStruct_ov70_0226E5A4 *param3);

extern const VecFx32 ov49_0226A4D8[4];

extern const VecFx32 ov49_0226A508[4];

extern const UnkStruct_ov70_0226E5A4 ov49_0226A70C[39];

void ov49_02267908(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

BOOL ov49_02265434(UnkStruct_ov70_022692B4 *param0, s32 param1);
void ov49_022655E0(const UnkStruct_ov70_022692B4 *param0, fx32 *param1, fx32 *param2, fx32 *param3);
void ov49_02265B14(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);
BOOL ov49_02267A1C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

void ov49_02267A84(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

void ov49_02267908(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    int v0, v1;
    VecFx32 v2;
    VecFx32 v3;
    VecFx32 v4;
    u32 v5;
    u32 v6;

    ov49_02259154(param1->unk_08, &v2);

    for (v0 = 0; v0 < param2; v0++) {
        v6 = 13 + v0;

        if (v6 > 15) {
            v6 = 15;
        }

        for (v1 = 0; v1 < 4; v1++) {
            v5 = (v0 * 4) + v1;
            ov49_02265980(param0, param1, v5, &ov49_0226A70C[v6]);
            VEC_Add(&v2, &ov49_0226A4D8[v1], &v3);
            VEC_Add(&v3, &ov49_0226A508[v1], &v4);
            sub_020182A8(&param1->unk_0C[v5], v3.x, v3.y, v3.z);
            sub_020182A0(&param1->unk_0C[v5], 0);
            param1->unk_954.val3.unk_04[v5] = 0;
            ov49_0226540C(&param1->unk_954.val3.unk_14[v5], v3.x, v4.x, v3.y, v4.y, v3.z, v4.z, 14);
        }
    }

    param1->unk_954.val3.unk_02 = param2;
    param1->unk_954.val1.unk_01 = 0;
    param1->unk_954.val1.unk_00 = 0;
    param1->unk_954.val3.unk_03 = 0;
}

BOOL ov49_02267A1C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    BOOL v0;
    VecFx32 v1;

    param1->unk_954.val3.unk_04[param2]++;

    v0 = ov49_02265434(&param1->unk_954.val3.unk_14[param2], param1->unk_954.val3.unk_04[param2]);

    ov49_022655E0(&param1->unk_954.val3.unk_14[param2], &v1.x, &v1.y, &v1.z);
    sub_020182A8(&param1->unk_0C[param2], v1.x, v1.y, v1.z);
    ov49_02265B14(param0, param1, param2, 0);

    return v0;
}

void ov49_02267A84(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    int v0;
    VecFx32 v1;

    for (v0 = 0; v0 < param2; v0++) {
        ov49_02265980(param0, param1, v0, &ov49_0226A70C[0 + v0]);
        ov49_02259154(param1->unk_08, &v1);

        v1.y += (FX32_CONST(8));
        v1.z += (FX32_CONST(6));

        sub_020182A8(&param1->unk_0C[v0], v1.x, v1.y, v1.z);
        sub_020182A0(&param1->unk_0C[v0], 0);
    }

    param1->unk_954.val1.unk_00 = param2;
}
