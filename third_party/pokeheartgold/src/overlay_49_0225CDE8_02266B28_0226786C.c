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

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

BOOL ov49_0226786C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

BOOL ov49_0226786C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3) {
    if (param1->unk_954.val1.unk_0C[param2] != param3) {
        param1->unk_954.val1.unk_0C[param2] = param3;
        param1->unk_954.val1.unk_08[param2] = 0;
        ov49_02265BE8(param0, param1, param2, 0, (param3 * (FX32_ONE * 2)));
        return 1;
    }

    return 0;
}

void sub_020182A0(Field3dObject *obj, BOOL visible);

fx32 ov49_02265C40(const UnkStruct_ov70_02269204 *param0, const UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

void ov49_0226789C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

void ov49_0226789C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    fx32 v0;
    u32 v1 = param1->unk_954.val1.unk_0C[param2];

    if (param1->unk_954.val1.unk_08[param2] <= 0) {
        v0 = ov49_02265C40(param0, param1, param2, 0);

        if (v0 == (v1 * (FX32_ONE * 2))) {
            v0 = (v1 * (FX32_ONE * 2)) + FX32_ONE;
        } else {
            if (v1 != 4) {
                v0 = (v1 * (FX32_ONE * 2));
            } else {
                sub_020182A0(&param1->unk_0C[param2], 0);
            }
        }

        ov49_02265BE8(param0, param1, param2, 0, v0);

        param1->unk_954.val1.unk_08[param2] = 8;
    }

    param1->unk_954.val1.unk_08[param2]--;
}
