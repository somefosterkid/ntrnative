#include "global.h"
#include "overlay_45_unk_struct_ov66_0222e294.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

struct Field3DModelAnimation;

struct Field3dModel;

struct Field3dObject;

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

typedef struct {
    u16 unk_00;
    u16 unk_02;
} UnkStruct_ov70_0226E514;

void ov49_02265BE8(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3, fx32 param4);

extern const UnkStruct_ov70_0226E514 ov49_0226A67C[3][12];

UnkStruct_ov70_02269204 *ov70_02269190(WiFiPlazaSystem *param0, UnkStruct_ov70_0225C894 *param1, UnkStruct_ov70_02260AD4 *param2, UnkStruct_ov70_0225CA20 *param3, enum HeapID heapID, u32 heapID2);

BOOL ov49_02267AF0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

BOOL ov49_02267AF0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {
    u32 v1;
    UnkStruct_ov70_0226E514 v2;

    v1 = (param1->unk_02 * 12) / 48;

    if (v1 != param1->unk_954.val2.unk_00) {
        param1->unk_954.val2.unk_00 = v1;

        if (v1 > 0) {
            v2 = ov49_0226A67C[param2][v1 - 1];
            sub_020182A0(&param1->unk_0C[v2.unk_00], 0);
        }

        v2 = ov49_0226A67C[param2][v1];

        if (0 != v2.unk_02) {
            ov49_02265BE8(param0, param1, v2.unk_00, 0, ((fx32)(((v2.unk_02) > 0) ? ((v2.unk_02) * (1 << 12) + 0.5f) : ((v2.unk_02) * (1 << 12) - 0.5f))));
            ov49_02265BE8(param0, param1, v2.unk_00, 1, ((fx32)(((v2.unk_02) > 0) ? ((v2.unk_02) * (1 << 12) + 0.5f) : ((v2.unk_02) * (1 << 12) - 0.5f))));
            sub_020182A0(&param1->unk_0C[v2.unk_00], 1);
        } else {
            sub_020182A0(&param1->unk_0C[v2.unk_00], 0);
        }
    }

    if (param1->unk_02 < 48) {
        param1->unk_02++;
    }

    if (param1->unk_02 >= 48) {
        return 1;
    }

    return 0;
}
