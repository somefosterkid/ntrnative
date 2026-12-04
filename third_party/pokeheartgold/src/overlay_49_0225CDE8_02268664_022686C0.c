#include "global.h"

#include "overlay_49.h"


void ov49_022686C0(UnkStruct_ov70_0226C568 *param0, const UnkStruct_ov70_0226E678 *param1) {
    s32 i;

    ov49_02268640(&param0->unk_00[0], &param1->unk_00);
    for (i = 0; i < 4; i++) {
        ov49_02268640(&param0->unk_08[i], &param1->unk_02[i]);
    }
}
