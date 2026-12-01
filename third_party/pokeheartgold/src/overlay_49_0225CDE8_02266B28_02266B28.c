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

typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov63_0222CC3C;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

u32 ov49_022589C4(const UnkStruct_ov70_0225C894 *param0, u16 param1, u16 param2);

extern UnkStruct_ov70_0225CC54 *ov49_02258DAC(UnkStruct_ov70_0225CA20 *param0);

extern UnkStruct_ov63_0222CC3C ov49_02258E34(const UnkStruct_ov70_0225CC54 *param0);

extern void ov49_02259130(UnkStruct_ov70_0225CC54 *param0, BOOL param1);

extern void ov49_0225CC44(UnkStruct_ov70_02260AD4 *param0);

void ov49_02265980(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, const UnkStruct_ov70_0226E5A4 *param3);

extern void ov49_02266C6C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

extern void ov49_02266D04(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

extern BOOL ov49_0226786C(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, u32 param3);

extern const UnkStruct_ov70_0226E5A4 ov49_0226A70C[39];

UnkStruct_ov70_02269204 *ov70_02269190(WiFiPlazaSystem *param0, UnkStruct_ov70_0225C894 *param1, UnkStruct_ov70_02260AD4 *param2, UnkStruct_ov70_0225CA20 *param3, enum HeapID heapID, u32 heapID2);

void ov49_02266B28(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2);

void ov49_02266B28(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2) {

    {
        if (param1->unk_08 == ov49_02258DAC(param0->unk_04)) {
            ov49_0225CC44(param0->unk_08);
        }
    }

    {
        UnkStruct_ov63_0222CC3C v1;
        u32 v2;

        v1 = ov49_02258E34(param1->unk_08);
        v2 = ov49_022589C4(param0->unk_0C, (v1.unk_00) / 16, (v1.unk_02) / 16);

        if (v2 == 42) {
            param1->unk_954.val1.unk_11 = 1;
        } else {
            param1->unk_954.val1.unk_11 = 0;
        }
    }

    switch (param2) {
    case 1:
        ov49_02265980(param0, param1, 0, &ov49_0226A70C[16]);
        ov49_0226786C(param0, param1, 0, 0);
        break;
    case 2:
        ov49_02265980(param0, param1, 0, &ov49_0226A70C[16]);
        ov49_02265980(param0, param1, 1, &ov49_0226A70C[17]);
        ov49_0226786C(param0, param1, 0, 2);
        ov49_0226786C(param0, param1, 1, 1);
        break;
    default:
    case 3:
        ov49_02265980(param0, param1, 0, &ov49_0226A70C[16]);
        ov49_02265980(param0, param1, 1, &ov49_0226A70C[17]);
        ov49_02265980(param0, param1, 2, &ov49_0226A70C[18]);
        ov49_0226786C(param0, param1, 0, 0);
        ov49_0226786C(param0, param1, 1, 2);
        ov49_0226786C(param0, param1, 2, 1);
        break;
    }

    param1->unk_954.val1.unk_01 = param2;
    ov49_02259130(param1->unk_08, 0);

    if (param1->unk_954.val1.unk_11 == 0) {
        ov49_02266C6C(param0, param1);
    } else {
        ov49_02266D04(param0, param1);
    }
}
