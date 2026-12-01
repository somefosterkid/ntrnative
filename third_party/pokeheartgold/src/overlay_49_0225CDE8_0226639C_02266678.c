#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"
#include "overlay_45_unk_struct_ov66_0222e294.h"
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

BOOL sub_020182A4(const Field3dObject *obj);

BOOL ov49_02265B28(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

BOOL ov49_02266678(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_02266678(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    int v0;
    BOOL v1;
    u32 v2;
    u32 v3;

    if ((param1->unk_02 + 1) <= 54) {
        param1->unk_02++;
    }

    v2 = (param1->unk_02 * 6) / 54;

    for (v0 = param1->unk_954.val1.unk_01; v0 < v2; v0++) {
        v3 = v0 % 3;

        if (v3 < param1->unk_954.val1.unk_00) {
            sub_020182A0(&param1->unk_0C[v3], 1);
        }
    }

    param1->unk_954.val1.unk_01 = v2;

    v1 = 1;

    for (v0 = 0; v0 < param1->unk_954.val1.unk_00; v0++) {
        if (sub_020182A4(&param1->unk_0C[v0]) == 1) {
            v1 = ov49_02265B28(param0, param1, v0, 0);

            if (v1) {
                sub_020182A0(&param1->unk_0C[v0], 0);
                ov49_02265BE8(param0, param1, v0, 0, 0);
            }
        }
    }

    if ((param1->unk_954.val1.unk_01 >= 6) && (v1 == 1)) {
        return 1;
    }

    return 0;
}
