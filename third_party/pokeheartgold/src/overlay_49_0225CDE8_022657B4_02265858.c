#include "global.h"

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

void sub_020180F8(Field3DModelAnimation *anim, NNSFndAllocator *allocator);

void ov49_02265858(UnkStruct_ov70_02269204 *param0);

void ov49_02265858(UnkStruct_ov70_02269204 *param0) {
    int v0;

    for (v0 = 0; v0 < 16; v0++) {
        if (param0->unk_106DC[v0].fileDataRaw != NULL) {
            sub_020180F8(&param0->unk_106DC[v0], &param0->unk_1081C);
            param0->unk_106DC[v0].fileDataRaw = NULL;
        }
    }
}
