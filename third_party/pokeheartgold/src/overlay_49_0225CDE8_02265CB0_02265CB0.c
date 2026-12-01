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

void sub_020182A8(Field3dObject *obj, fx32 x, fx32 y, fx32 z);

void ov49_02259154(const UnkStruct_ov70_0225CC54 *param0, VecFx32 *param1);

void ov49_02265980(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 param2, const UnkStruct_ov70_0226E5A4 *param3);

extern const UnkStruct_ov70_0226E5A4 ov49_0226A70C[39];

UnkStruct_ov70_02269204 *ov70_02269190(WiFiPlazaSystem *param0, UnkStruct_ov70_0225C894 *param1, UnkStruct_ov70_02260AD4 *param2, UnkStruct_ov70_0225CA20 *param3, enum HeapID heapID, u32 heapID2);

void ov49_02265CB0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02265CB0(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    int v0;
    VecFx32 v1;

    for (v0 = 0; v0 < 3; v0++) {
        ov49_02265980(param0, param1, v0, &ov49_0226A70C[3 + v0]);
        ov49_02259154(param1->unk_08, &v1);

        v1.y += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))) + (FX_MulInline(((fx32)0x0000000000001000L) * v0, ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f)))));

        sub_020182A8(&param1->unk_0C[v0], v1.x, v1.y, v1.z);
        sub_020182A0(&param1->unk_0C[v0], 0);
    }

    param1->unk_954.val2.unk_00 = 0xff;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void sub_020182E0(Field3dObject *obj, s16 angle, enum RotationAxis axis);
#else
void sub_020182E0(Field3dObject *obj, u16 angle, enum RotationAxis axis);
#endif

u32 ov49_02258E60(const UnkStruct_ov70_0225CC54 *param0, int param1);

void ov49_02265D10(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02265D10(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    VecFx32 v0, v1;
    u32 v2;

    ov49_02265980(param0, param1, 1, &ov49_0226A70C[9]);
    ov49_02265980(param0, param1, 0, &ov49_0226A70C[12]);
    sub_020182A0(&param1->unk_0C[1], 0);
    ov49_02259154(param1->unk_08, &v0);

    v0.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));
    v0.x += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));
    v1 = v0;
    v1.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));

    param1->unk_954.val1.unk_04 = 8;

    v2 = ov49_02258E60(param1->unk_08, 6);

    switch (v2) {
    case 0:
        v0.z -= ((fx32)(((28) > 0) ? ((28) * (1 << 12) + 0.5f) : ((28) * (1 << 12) - 0.5f)));
        v1.z -= ((fx32)(((14) > 0) ? ((14) * (1 << 12) + 0.5f) : ((14) * (1 << 12) - 0.5f)));
        sub_020182E0(&param1->unk_0C[1], ((270 * 0xffff) / 360), (enum RotationAxis)(1));
        break;
    case 1:
        v0.z += ((fx32)(((24) > 0) ? ((24) * (1 << 12) + 0.5f) : ((24) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((11) > 0) ? ((11) * (1 << 12) + 0.5f) : ((11) * (1 << 12) - 0.5f)));
        sub_020182E0(&param1->unk_0C[1], ((90 * 0xffff) / 360), (enum RotationAxis)(1));
        break;
    case 2:
        v0.x -= ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x -= ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));
        sub_020182E0(&param1->unk_0C[1], ((0 * 0xffff) / 360), (enum RotationAxis)(1));
        break;
    case 3:
        v0.x += ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x += ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));
        sub_020182E0(&param1->unk_0C[1], ((180 * 0xffff) / 360), (enum RotationAxis)(1));
        break;
    default:
        break;
    }

    sub_020182A8(&param1->unk_0C[1], v0.x, v0.y, v0.z);
    sub_020182A8(&param1->unk_0C[0], v1.x, v1.y, v1.z);
}

void ov49_02265E54(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02265E54(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    VecFx32 v0, v1;
    u32 v2;

    ov49_02265980(param0, param1, 1, &ov49_0226A70C[9]);
    ov49_02265980(param0, param1, 0, &ov49_0226A70C[12]);
    ov49_02265980(param0, param1, 2, &ov49_0226A70C[10]);
    sub_020182A0(&param1->unk_0C[1], 0);
    ov49_02259154(param1->unk_08, &v0);

    v0.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));
    v0.x += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));
    v1 = v0;
    v1.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));

    param1->unk_954.val1.unk_04 = 8;
    param1->unk_954.val2.unk_04[1] = 8;

    v2 = ov49_02258E60(param1->unk_08, 6);

    switch (v2) {
    case 0:
        v0.z -= ((fx32)(((28) > 0) ? ((28) * (1 << 12) + 0.5f) : ((28) * (1 << 12) - 0.5f)));
        v1.z -= ((fx32)(((14) > 0) ? ((14) * (1 << 12) + 0.5f) : ((14) * (1 << 12) - 0.5f)));
        sub_020182E0(&param1->unk_0C[1], (((270 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((270 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[2], v0.x - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        break;
    case 1:
        v0.z += ((fx32)(((24) > 0) ? ((24) * (1 << 12) + 0.5f) : ((24) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((11) > 0) ? ((11) * (1 << 12) + 0.5f) : ((11) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((90 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((90 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[2], v0.x + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        break;
    case 2:
        v0.x -= ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x -= ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((0 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((0 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x, v0.y, v0.z - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[2], v0.x, v0.y, v0.z + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        break;
    case 3:
        v0.x += ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x += ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((180 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((180 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x, v0.y, v0.z + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[2], v0.x, v0.y, v0.z - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        break;
    default:
        break;
    }

    sub_020182A8(&param1->unk_0C[0], v1.x, v1.y, v1.z);
}

void ov49_02266088(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1);

void ov49_02266088(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1) {
    VecFx32 v0, v1;
    u32 v2;

    ov49_02265980(param0, param1, 1, &ov49_0226A70C[9]);
    ov49_02265980(param0, param1, 0, &ov49_0226A70C[12]);
    ov49_02265980(param0, param1, 2, &ov49_0226A70C[10]);
    ov49_02265980(param0, param1, 3, &ov49_0226A70C[11]);

    sub_020182A0(&param1->unk_0C[1], 0);

    param1->unk_954.val1.unk_04 = 8;
    param1->unk_954.val2.unk_04[1] = 8;
    param1->unk_954.val2.unk_04[2] = 8;

    ov49_02259154(param1->unk_08, &v0);

    v0.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));
    v0.x += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));
    v1 = v0;
    v1.y += ((fx32)(((16) > 0) ? ((16) * (1 << 12) + 0.5f) : ((16) * (1 << 12) - 0.5f)));
    v2 = ov49_02258E60(param1->unk_08, 6);

    switch (v2) {
    case 0:
        v0.z -= ((fx32)(((28) > 0) ? ((28) * (1 << 12) + 0.5f) : ((28) * (1 << 12) - 0.5f)));
        v1.z -= ((fx32)(((14) > 0) ? ((14) * (1 << 12) + 0.5f) : ((14) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((270 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((270 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[3], ((270 * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[2], v0.x - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[3], v0.x, v0.y, v0.z);
        break;
    case 1:
        v0.z += ((fx32)(((24) > 0) ? ((24) * (1 << 12) + 0.5f) : ((24) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((11) > 0) ? ((11) * (1 << 12) + 0.5f) : ((11) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((90 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((90 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[3], ((90 * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[2], v0.x + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))), v0.y, v0.z);
        sub_020182A8(&param1->unk_0C[3], v0.x, v0.y, v0.z);
        break;
    case 2:
        v0.x -= ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x -= ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((0 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((0 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[3], ((0 * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x, v0.y, v0.z - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[2], v0.x, v0.y, v0.z + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[3], v0.x, v0.y, v0.z);
        break;
    case 3:
        v0.x += ((fx32)(((23) > 0) ? ((23) * (1 << 12) + 0.5f) : ((23) * (1 << 12) - 0.5f)));
        v1.x += ((fx32)(((7) > 0) ? ((7) * (1 << 12) + 0.5f) : ((7) * (1 << 12) - 0.5f)));
        v1.z += ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f)));

        sub_020182E0(&param1->unk_0C[1], (((180 - 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[2], (((180 + 40) * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182E0(&param1->unk_0C[3], ((180 * 0xffff) / 360), (enum RotationAxis)(1));
        sub_020182A8(&param1->unk_0C[1], v0.x, v0.y, v0.z + ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[2], v0.x, v0.y, v0.z - ((fx32)(((8) > 0) ? ((8) * (1 << 12) + 0.5f) : ((8) * (1 << 12) - 0.5f))));
        sub_020182A8(&param1->unk_0C[3], v0.x, v0.y, v0.z);
        break;
    default:
        break;
    }

    sub_020182A8(&param1->unk_0C[0], v1.x, v1.y, v1.z);
}
