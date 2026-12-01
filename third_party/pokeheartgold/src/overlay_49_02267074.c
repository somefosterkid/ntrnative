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

void ov49_02259154(const UnkStruct_ov70_0225CC54 *param0, VecFx32 *param1);

void ov49_0226540C(UnkStruct_ov70_022692B4 *param0, fx32 param1, fx32 param2, fx32 param3, fx32 param4, fx32 param5, fx32 param6, s32 param7);

void ov49_02267074(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

u32 ov49_022670D4(UnkStruct_ov70_02269204 *param_1, void *param_2);
u32 ov49_02267328(void *param_1, void *param_2);
BOOL ov49_022670B8(void *param_1, u8 *param_2);

void ov49_02267074(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    VecFx32 v0;

    ov49_02259154(param1->unk_08, &v0);
    ov49_0226540C(&param1->unk_954.val1.unk_B0, v0.x, v0.x, v0.y, v0.y - ((fx32)(((2) > 0) ? ((2) * (1 << 12) + 0.5f) : ((2) * (1 << 12) - 0.5f))), v0.z, v0.z, 1);

    param1->unk_954.val1.unk_02 = 0;
    param1->unk_954.val1.unk_00 = 0;
}

BOOL ov49_022670B8(void *param_1, u8 *param_2) {
    unsigned char new_var;
    new_var = *((s8 *)(param_2 + 0x965));
    if (new_var == 0) {
        return ov49_022670D4(param_1, param_2);
    }
    return ov49_02267328(param_1, param_2);
}
