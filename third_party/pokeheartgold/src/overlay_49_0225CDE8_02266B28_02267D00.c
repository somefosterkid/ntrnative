#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "error_handling.h"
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

void ov49_02267D00(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02267D00(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    int v0;

    param1->unk_954.val7.unk_3B8 = 1;
    param1->unk_954.val7.unk_3BA = 0;

    for (v0 = 0; v0 < 2; v0++) {
        sub_020182A0(&param1->unk_0C[v0 + 16], 1);
    }
}

void ov49_02265B14(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

void ov49_02267D34(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02267D34(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    int v0;

    if (param1->unk_954.val7.unk_3B8 == 0) {
        return;
    }

    if (param1->unk_954.val7.unk_3BA < 13) {
        param1->unk_954.val7.unk_3BA++;
    } else {
        param1->unk_954.val7.unk_3B8 = 0;
    }

    for (v0 = 0; v0 < 2; v0++) {
        if (param1->unk_954.val7.unk_3BA < 13) {
            ov49_02265B14(param0, param1, v0 + 16, 0);
        } else {
            sub_020182A0(&param1->unk_0C[v0 + 16], 0);
        }
    }
}

void ov49_02267EBC(UnkStruct_ov70_0226BD64 *param0, Field3dObject *param1, Field3dObject *param2, Field3dObject *param3, Field3dObject *param4, const UnkStruct_ov70_0225CC54 *param5, u32 param6);

void ov49_02267D98(UnkStruct_ov70_0226BC40 *param0, const UnkStruct_ov70_0226E2EC *param1, u32 param2, u32 param3, u32 param4, UnkStruct_ov70_02269800 *param5);

void ov49_02267D98(UnkStruct_ov70_0226BC40 *param0, const UnkStruct_ov70_0226E2EC *param1, u32 param2, u32 param3, u32 param4, UnkStruct_ov70_02269800 *param5) {
    int v0;

    param0->val7.unk_3B0 = param1;
    param0->val7.unk_3B4 = param2;
    param0->val7.unk_3B6 = param3;

    for (v0 = 0; v0 < 4; v0++) {
        ov49_02267EBC(&param0->val7.unk_00[v0], &param5->unk_0C[(v0 * 4) + 0], &param5->unk_0C[(v0 * 4) + 1], &param5->unk_0C[(v0 * 4) + 2], &param5->unk_0C[(v0 * 4) + 3], param5->unk_08, param4);
    }
}

void ov49_02267EF8(UnkStruct_ov70_0226BD64 *param0, u32 param1);

BOOL ov49_02267F40(UnkStruct_ov70_0226BD64 *param0);

int ov49_02267E18(UnkStruct_ov70_0226BC40 *param0, u32 param1);

int ov49_02267E18(UnkStruct_ov70_0226BC40 *param0, u32 param1) {
    int v0;
    UnkStruct_ov70_0226E2EC v1;
    BOOL v2;
    BOOL v3;
    BOOL v4 = 0;

    for (v0 = 0; v0 < param0->val7.unk_3B4; v0++) {
        v1 = param0->val7.unk_3B0[v0];

        if (v1.unk_00 == param1) {
            GF_ASSERT(v1.unk_02 < 4);
            GF_ASSERT(v1.unk_03 <= 4);
            ov49_02267EF8(&param0->val7.unk_00[v1.unk_02], v1.unk_03);
            v4 = 1;
        }
    }

    v3 = 1;

    for (v0 = 0; v0 < 4; v0++) {
        v2 = ov49_02267F40(&param0->val7.unk_00[v0]);

        if (v2 == 0) {
            v3 = 0;
        }
    }

    if ((param0->val7.unk_3B6 <= param1) && (v3 == 1)) {
        v4 = 2;
    }

    return v4;
}
