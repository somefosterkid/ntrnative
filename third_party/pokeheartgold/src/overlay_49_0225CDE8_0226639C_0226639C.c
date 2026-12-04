#include "global.h"

#include "overlay_49_unk_struct_ov70_02269800.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

void ov49_02265980(struct UnkStruct_ov70_02269204_t *, UnkStruct_ov70_02269800 *, u32, const UnkStruct_ov70_0226E5A4 *);

void ov49_02267D98(UnkStruct_ov70_0226BC40 *, const UnkStruct_ov70_0226E2EC *, u32, u32, u32, UnkStruct_ov70_02269800 *);

extern const UnkStruct_ov70_0226E2EC ov49_0226A454;

extern const UnkStruct_ov70_0226E5A4 ov49_0226A70C[39];

extern u8 ov49_0226A7A8;

void ov49_0226639C(struct UnkStruct_ov70_02269204_t *arg0, UnkStruct_ov70_02269800 *arg1);

void ov49_0226639C(struct UnkStruct_ov70_02269204_t *arg0, UnkStruct_ov70_02269800 *arg1) {
    s32 v1;
    u8 *v2;

    v2 = &ov49_0226A7A8;
    v1 = 0;
    do {
        ov49_02265980(arg0, arg1, v1, &ov49_0226A70C[*v2]);
        v1 += 1;
        v2 += 1;
    } while (v1 < 0x10);
    ov49_02267D98(&arg1->unk_954, &ov49_0226A454, 2, 0x21, 0, arg1);
}
