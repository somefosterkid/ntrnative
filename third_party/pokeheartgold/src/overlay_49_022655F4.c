#include "global.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "unk_02005D10.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

void ov49_022655F4(UnkStruct_ov70_0226949C *param0, u16 param1, u16 param2, fx32 param3);

void ov49_02265660(void *arg0, s32 *arg1);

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
UnkStruct_ov70_0225CC54 *ov49_02258DAC(UnkStruct_ov70_0225CA20 *param0);
BOOL ov49_02258F70(const UnkStruct_ov70_0225CC54 *param0);
BOOL sub_0200606C(u32 seqID, int playerID);
void ov49_02265668(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 seqID);

void ov49_022655F4(UnkStruct_ov70_0226949C *param0, u16 param1, u16 param2, fx32 param3) {
    param0->unk_00 = param1;
    param0->unk_02 = param2;
    param0->unk_04 = param3;
    param0->unk_08 = FX_Mul(FX_SinIdx(param1), param0->unk_04);
}

void ov49_02265628(UnkStruct_ov70_0226949C *param0);

void ov49_02265628(UnkStruct_ov70_0226949C *param0) {
    param0->unk_00 += param0->unk_02;
    param0->unk_08 = FX_Mul(FX_SinIdx(param0->unk_00), param0->unk_04);
}

void ov49_02265660(void *arg0, s32 *arg1) {
    *arg1 = *(s32 *)((u8 *)arg0 + 8);
}

void ov49_02265668(UnkStruct_ov70_02269204 *param0, UnkStruct_ov70_02269800 *param1, u32 seqID) {
    if (param1->unk_08 == ov49_02258DAC(param0->unk_04)) {
        sub_0200606C((u16)seqID, 5);
    } else {
        if (ov49_02258F70(param1->unk_08) == 0) {
            PlaySE(seqID);
        }
    }
}
