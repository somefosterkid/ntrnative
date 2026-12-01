#include "global.h"

#include "constants/heap.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "filesystem.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

typedef enum HeapID HeapID;

struct Field3DModelAnimation;

struct Field3dModel;

struct Field3dObject;

struct NARC;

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

void sub_020180BC(Field3DModelAnimation *anim, const Field3dModel *model, NARC *narc, u32 memberIndex, enum HeapID heapID, NNSFndAllocator *allocator);

extern const UnkStruct_ov70_0226E5A4 ov49_0226A70C[39];

UnkStruct_ov70_02269204 *ov70_02269190(WiFiPlazaSystem *param0, UnkStruct_ov70_0225C894 *param1, UnkStruct_ov70_02260AD4 *param2, UnkStruct_ov70_0225CA20 *param3, enum HeapID heapID, u32 heapID2);

void ov49_022657B4(UnkStruct_ov70_02269204 *param0, NARC *param1, u32 param2);

void ov49_022657B4(UnkStruct_ov70_02269204 *param0, NARC *param1, u32 param2) {
    int v0, v1;

    for (v0 = 0; v0 < 39; v0++) {
        for (v1 = 0; v1 < 2; v1++) {
            if (ov49_0226A70C[v0].unk_02[v1] != 17) {
                if (param0->unk_106DC[ov49_0226A70C[v0].unk_02[v1]].fileDataRaw == 0L) {
                    param0->unk_10550[ov49_0226A70C[v0].unk_00].texture = NNS_G3dGetTex(param0->unk_10640[ov49_0226A70C[v0].unk_01]);
                    sub_020180BC(&param0->unk_106DC[ov49_0226A70C[v0].unk_02[v1]], &param0->unk_10550[ov49_0226A70C[v0].unk_00], param1, 183 + ov49_0226A70C[v0].unk_02[v1], (HeapID)(param2), &param0->unk_1081C);
                }
            }
        }
    }
}
