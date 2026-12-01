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

BOOL ov49_02265968(const UnkStruct_ov70_02269800 *param0, u32 param1);

BOOL ov49_02265B28(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

BOOL ov49_02265B94(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

BOOL ov49_02266820(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_02266820(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    BOOL v0;
    BOOL v1;
    int v2;

    ((param1->unk_87C[0]->unk_02[0] != 17) ? (void)0 : GF_AssertFail());

    if (param1->unk_954.val2.unk_00 > 0) {
        param1->unk_954.val2.unk_00--;
        sub_020182A0(&param1->unk_0C[0], 0);
    } else {
        if (param1->unk_02 < 3) {
            if (ov49_02265968(param1, param1->unk_02 + 1) == 1) {
                sub_020182A0(&param1->unk_0C[0], 1);
                v0 = ov49_02265B28(param0, param1, 0, 0);

                if (v0 == 1) {
                    param1->unk_02++;
                    param1->unk_954.val2.unk_00 = 3;

                    if (param1->unk_02 < 3) {
                        ov49_02265BE8(param0, param1, 0, 0, 0);
                    } else {
                        sub_020182A0(&param1->unk_0C[0], 0);
                    }
                }
            }
        }
    }

    v1 = 1;

    for (v2 = 1; v2 <= 3; v2++) {
        if (ov49_02265968(param1, v2) == 1) {
            if (param1->unk_02 > (v2 - 1)) {
                sub_020182A0(&param1->unk_0C[v2], 1);
                v0 = ov49_02265B94(param0, param1, v2, 0, ((fx32)(((2.50f) > 0) ? ((2.50f) * (1 << 12) + 0.5f) : ((2.50f) * (1 << 12) - 0.5f))));

                if (v0 == 0) {
                    v1 = 0;
                } else {
                    s32 v3;
                    s32 v4;

                    v4 = v2 - 1;

                    if (param1->unk_954.val2.unk_04[v4] == 0) {
                        sub_020182A0(&param1->unk_0C[v2], 0);
                        NNS_G3dMdlSetMdlAlphaAll(param0->unk_10550[param1->unk_87C[v2]->unk_00].model, 31);
                    } else {
                        param1->unk_954.val2.unk_04[v4]--;
                        v3 = (param1->unk_954.val2.unk_04[v4] * 20) / 8;
                        NNS_G3dMdlSetMdlAlphaAll(param0->unk_10550[param1->unk_87C[v2]->unk_00].model, v3);
                        v1 = 0;
                    }
                }
            } else {
                v1 = 0;
            }
        }
    }

    return v1;
}

BOOL ov49_02266D60(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02266EF8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_022670B8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_02266978(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_02266978(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    BOOL v0;

    switch (param1->unk_01) {
    case 0:
        v0 = ov49_02266D60(param0, param1);

        if (v0) {
            param1->unk_01 = 1;
            ov49_02266EF8(param0, param1);
        }
        break;
    case 1:
        v0 = ov49_022670B8(param0, param1);

        if (v0) {
            return 1;
        }
        break;
    }

    return 0;
}

BOOL sub_020182A4(const Field3dObject *obj);

BOOL ov49_02267A1C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

BOOL ov49_022669B0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_022669B0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    BOOL v0;
    u32 v1;
    int v2;

    if (param1->unk_954.val1.unk_01 < param1->unk_954.val3.unk_02) {
        param1->unk_954.val1.unk_00++;

        if (param1->unk_954.val1.unk_00 >= 8) {
            param1->unk_954.val1.unk_00 = 0;
            param1->unk_954.val1.unk_01++;
        }

        v1 = (param1->unk_954.val1.unk_00 * 4) / 8;
        v1 += param1->unk_954.val1.unk_01 * 4;

        for (v2 = param1->unk_954.val3.unk_03; v2 < v1; v2++) {
            sub_020182A0(&param1->unk_0C[v2], 1);
        }

        param1->unk_954.val3.unk_03 = v1;
    }

    for (v2 = 0; v2 < param1->unk_954.val3.unk_03; v2++) {
        if (sub_020182A4(&param1->unk_0C[v2]) == 1) {
            v0 = ov49_02267A1C(param0, param1, v2);

            if (v0 == 1) {
                sub_020182A0(&param1->unk_0C[v2], 0);
            }
        }
    }

    if ((param1->unk_954.val1.unk_01 == param1->unk_954.val3.unk_02) && (v0 == 1)) {
        return 1;
    }

    return 0;
}

int ov49_02267E18(UnkStruct_ov70_0226BC40 *param0, u32 param1);

BOOL ov49_02266A88(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

BOOL ov49_02266A88(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    u32 v0 = ov49_02267E18(&param1->unk_954, param1->unk_02);
    param1->unk_02++;

    if (v0 == 2) {
        return 1;
    }

    return 0;
}
