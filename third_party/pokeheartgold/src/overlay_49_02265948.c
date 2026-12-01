#include "global.h"
struct UnkStruct_ov70_02269800;

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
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

void ov49_02265948(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

s32 ov49_02265958(struct UnkStruct_ov70_02269800 *arg0);
s32 ov49_02265968(u8 *arg0, s32 arg1);

void ov49_02265948(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    memset(param1, 0, sizeof(UnkStruct_ov70_02269800));
}

s32 ov49_02265958(UnkStruct_ov70_02269800 *arg0) {
    if (*((s32 *)&arg0->unk_08) != 0) {
        return 1;
    }
    return 0;
}

s32 ov49_02265968(u8 *arg0, s32 arg1) {
    if (*(s32 *)((u8 *)(arg0 + (arg1 * 4)) + 0x87C) != 0) {
        return 1;
    }
    return 0;
}
