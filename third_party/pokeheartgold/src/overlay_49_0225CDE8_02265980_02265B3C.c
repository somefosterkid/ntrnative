#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

struct UnkStruct_ov66_0222DFF8_t;

struct UnkStruct_ov70_0225C894_t;

struct UnkStruct_ov70_0225CA20_t;

struct UnkStruct_ov70_0225CC54_t;

struct UnkStruct_ov70_02260AD4_t;

struct UnkStruct_ov70_02269204_t;

typedef struct UnkStruct_ov66_0222DFF8_t WiFiPlazaSystem;

typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;

typedef struct UnkStruct_ov70_02269204_t UnkStruct_ov70_02269204;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

fx32 sub_020181A4(const Field3DModelAnimation *anim);

void ov49_02265B3C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

void ov49_02265B3C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4) {
    fx32 v0;
    Field3DModelAnimation *v1 = &param0->unk_106DC[param1->unk_87C[param2]->unk_02[param3]];
    v0 = sub_020181A4(v1);

    if ((param1->unk_8C4[param2][param3] + param4) < v0) {
        param1->unk_8C4[param2][param3] += param4;
    } else {
        param1->unk_8C4[param2][param3] = (param1->unk_8C4[param2][param3] + (FX32_ONE * 2)) % v0;
    }
}

BOOL ov49_02265B94(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

BOOL ov49_02265B94(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4) {
    fx32 v0;
    BOOL v1;
    Field3DModelAnimation *v2 = &param0->unk_106DC[param1->unk_87C[param2]->unk_02[param3]];
    v0 = sub_020181A4(v2);

    if ((param1->unk_8C4[param2][param3] + param4) < v0) {
        param1->unk_8C4[param2][param3] += param4;
        v1 = 0;
    } else {
        param1->unk_8C4[param2][param3] = v0 - FX32_HALF;
        v1 = 1;
    }

    return v1;
}

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4) {
    fx32 v0;
    Field3DModelAnimation *v1 = &param0->unk_106DC[param1->unk_87C[param2]->unk_02[param3]];
    v0 = sub_020181A4(v1);

    if (v0 < param4) {
        param1->unk_8C4[param2][param3] = v0 - FX32_HALF;
    } else {
        param1->unk_8C4[param2][param3] = param4;
    }
}
